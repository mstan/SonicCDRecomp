# Existing title-hook checks use the common title builder's test extension.
set(SEGACD_ENGINE_ROOT "${SEGACD_APP_ENGINE}")
set(genesis_root "${RECOMP_ROOT}")
set(cd_runner "${SEGACD_ENGINE_ROOT}/runner/cd")
set(sonic_cd_video_sources
  ../game/sonic_cd_world.c ../game/sonic_cd_view.c ../game/sonic_cd_culls.c
  ../game/sonic_cd_scene.c ../game/sonic_cd_render.c ../game/sonic_cd_widescreen.c)
# The machine renders through the shared HD video path.
set(segacd_test_video_sources "${genesis_root}/runner/video/genesis_hd_gpu.c"
  "${genesis_root}/runner/video/genesis_raster_jobs.c")
if(BUILD_TESTING)
    add_executable(cd_loading_service_test loading_service_test.c)
    target_link_libraries(cd_loading_service_test PRIVATE segacd::devices)
    target_include_directories(cd_loading_service_test PRIVATE "${cd_runner}" "${genesis_root}/runner"
        "${genesis_root}/external/m68k-recomp-core/runtime" "${genesis_root}/external/z80-recomp-core/include")
    target_compile_features(cd_loading_service_test PRIVATE c_std_11)
    if(MSVC)
        target_compile_definitions(cd_loading_service_test PRIVATE _CRT_SECURE_NO_WARNINGS)
        target_compile_options(cd_loading_service_test PRIVATE /W4 /WX)
    else()
        target_compile_options(cd_loading_service_test PRIVATE -Wall -Wextra -Werror)
    endif()
    add_test(NAME cd_loading_service COMMAND cd_loading_service_test)
    add_library(cd_scalar_render_model OBJECT sonic_cd_render_reference.c)
    target_compile_definitions(cd_scalar_render_model PRIVATE segacd_render_scanline=reference_render)
    target_include_directories(cd_scalar_render_model PRIVATE ../game "${cd_runner}" "${genesis_root}/runner" "${genesis_root}/runner/video"
        "${genesis_root}/external/m68k-recomp-core/runtime")
    add_executable(cd_render_diff render_diff.c ../game/sonic_cd_render.c
        ../game/sonic_cd_world.c ../game/sonic_cd_scene.c
        $<TARGET_OBJECTS:cd_scalar_render_model>)
    target_include_directories(cd_render_diff PRIVATE ../game "${cd_runner}" "${genesis_root}/runner" "${genesis_root}/runner/video"
        "${genesis_root}/external/m68k-recomp-core/runtime")
    target_compile_features(cd_render_diff PRIVATE c_std_11)
    # The reference compares against the shared VDP's captured-scanline path,
    # which renders through the shared HD video code.
    target_sources(cd_render_diff PRIVATE ${segacd_test_video_sources})
    target_link_libraries(cd_render_diff PRIVATE segacd::machine SDL2::SDL2)
    add_test(NAME cd_render_diff COMMAND cd_render_diff)

    add_executable(segacd_sonic_cd_view_test sonic_cd_view_test.c
        ../game/sonic_cd_view.c ../game/sonic_cd_culls.c)
    target_include_directories(segacd_sonic_cd_view_test PRIVATE ../game)
    target_link_libraries(segacd_sonic_cd_view_test PRIVATE segacd::machine)
    add_test(NAME segacd_sonic_cd_view COMMAND segacd_sonic_cd_view_test)

    # The engine's synthetic Z80 fixtures are generated in the build tree.
    set(z80_fixture_dir "${CMAKE_CURRENT_BINARY_DIR}/fixtures/z80_native")
    add_custom_command(OUTPUT "${z80_fixture_dir}/proof_control_step.c" "${z80_fixture_dir}/proof_control_step.h"
            "${z80_fixture_dir}/proof_ldi_step.c" "${z80_fixture_dir}/proof_ldi_step.h"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${z80_fixture_dir}"
        COMMAND segacd_z80_fixture_generate "${z80_fixture_dir}"
        DEPENDS segacd_z80_fixture_generate VERBATIM)
    add_executable(segacd_machine_test machine_test.c "${z80_fixture_dir}/proof_control_step.c"
        ${sonic_cd_video_sources} ${segacd_test_video_sources})
    target_include_directories(segacd_machine_test PRIVATE ../game "${SEGACD_ENGINE_ROOT}/tests/segacd"
        "${CMAKE_CURRENT_BINARY_DIR}")
    target_link_libraries(segacd_machine_test PRIVATE segacd::machine SDL2::SDL2)
    add_test(NAME segacd_machine COMMAND segacd_machine_test)
endif()
