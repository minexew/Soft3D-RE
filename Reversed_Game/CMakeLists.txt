cmake_minimum_required(VERSION 3.16)
project(Reversed_Game LANGUAGES CXX)

set(SOFT3D_BUILD_ID "" CACHE STRING "Build identifier stored in replay movies (auto-detects Git when empty)")
set(SOFT3D_EFFECTIVE_BUILD_ID "${SOFT3D_BUILD_ID}")
if(NOT SOFT3D_EFFECTIVE_BUILD_ID)
    find_package(Git QUIET)
    if(GIT_FOUND)
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" describe --always --dirty
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
            RESULT_VARIABLE SOFT3D_GIT_RESULT
            OUTPUT_VARIABLE SOFT3D_GIT_OUTPUT
            ERROR_QUIET
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
        if(SOFT3D_GIT_RESULT EQUAL 0)
            set(SOFT3D_EFFECTIVE_BUILD_ID "${SOFT3D_GIT_OUTPUT}")
        endif()
    endif()
    if(NOT SOFT3D_EFFECTIVE_BUILD_ID)
        set(SOFT3D_EFFECTIVE_BUILD_ID "unknown")
    endif()
endif()
message(STATUS "Soft3D build identifier: ${SOFT3D_EFFECTIVE_BUILD_ID}")

if(NOT CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT WIN32)
    message(FATAL_ERROR "The reconstructed game supports Linux and Windows targets")
endif()

set(SOFT3D_PLATFORM_SOURCES
    src/platform/File.cpp
    src/platform/StdioLog.cpp
    src/platform/SystemClock.cpp
)
if(WIN32)
    list(APPEND SOFT3D_PLATFORM_SOURCES src/platform/windows/Memory.cpp)
else()
    list(APPEND SOFT3D_PLATFORM_SOURCES src/platform/linux/Memory.cpp)
endif()

set(SOFT3D_LOG_BACKEND "NULL" CACHE STRING "Logging backend: NULL or STDIO")
set_property(CACHE SOFT3D_LOG_BACKEND PROPERTY STRINGS NULL STDIO)
string(TOUPPER "${SOFT3D_LOG_BACKEND}" SOFT3D_LOG_BACKEND)

add_library(soft3d
    ${SOFT3D_PLATFORM_SOURCES}
    src/platform/dummy/DummyAudioBackend.cpp
    src/platform/dummy/DummyVideoBackend.cpp
    src/soft3d/Animation.cpp
    src/soft3d/AudioData.cpp
    src/soft3d/AudioDevice.cpp
    src/soft3d/AudioManager.cpp
    src/soft3d/BasicShader.cpp
    src/soft3d/BezierCurve3.cpp
    src/soft3d/Bsp.cpp
    src/soft3d/BspCollision.cpp
    src/soft3d/BspEffects.cpp
    src/soft3d/BspRender.cpp
    src/soft3d/Camera.cpp
    src/soft3d/CameraSpot.cpp
    src/soft3d/Dialog.cpp
    src/soft3d/Engine.cpp
    src/soft3d/Effects.cpp
    src/soft3d/Fixed.cpp
    src/soft3d/Font.cpp
    src/soft3d/GameConfig.cpp
    src/soft3d/GameEngine.cpp
    src/soft3d/GameUIDlg.cpp
    src/soft3d/Geometry.cpp
    src/soft3d/Input.cpp
    src/soft3d/MenuBackdrop.cpp
    src/soft3d/MenuDialogs.cpp
    src/soft3d/Object.cpp
    src/soft3d/ObjectRes.cpp
    src/soft3d/PresentationShaders.cpp
    src/soft3d/Raster.cpp
    src/soft3d/Renderable.cpp
    src/soft3d/Renderer.cpp
    src/soft3d/Resource.cpp
    src/soft3d/ScreenBlitter.cpp
    src/soft3d/SimpleScript.cpp
    src/soft3d/SoundInstance.cpp
    src/soft3d/Stream.cpp
    src/soft3d/Texture.cpp
    src/soft3d/TextureTarget.cpp
    src/soft3d/TextureRes.cpp
    src/soft3d/UiManager.cpp
    src/soft3d/Units.cpp
    src/soft3d/VID_impl.cpp
    src/soft3d/s3dBase.cpp
    src/soft3d/s3dBaseMath.cpp
    src/soft3d/s3dFilePak.cpp
    src/soft3d/s3dIO.cpp
    src/soft3d/s3dImageLoader.cpp
    src/soft3d/s3dLog.cpp
    src/soft3d/s3dResManager.cpp
)
target_include_directories(soft3d PUBLIC src)
target_compile_features(soft3d PUBLIC cxx_std_17)
target_compile_definitions(soft3d PUBLIC SOFT3D_BUILD_ID=\"${SOFT3D_EFFECTIVE_BUILD_ID}\")
if(SOFT3D_LOG_BACKEND STREQUAL "STDIO")
    target_compile_definitions(soft3d PUBLIC SOFT3D_LOG_BACKEND_STDIO=1)
elseif(NOT SOFT3D_LOG_BACKEND STREQUAL "NULL")
    message(FATAL_ERROR "SOFT3D_LOG_BACKEND must be NULL or STDIO")
endif()
option(SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER
    "Decode high-nibble-first WAR audio instead of low-nibble-first SAU audio" OFF)
if(SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER)
    target_compile_definitions(soft3d PUBLIC SOFT3D_AUDIO_REVERSE_NIBBLE_ORDER)
endif()
option(SOFT3D_TRIG_USE_MATH
    "Use host trigonometry instead of the original sine and tangent lookup tables" OFF)
if(SOFT3D_TRIG_USE_MATH)
    target_compile_definitions(soft3d PUBLIC SOFT3D_TRIG_USE_MATH=1)
endif()
option(SOFT3D_SPK_ENGLISH_LAYOUT
    "Use 32-byte-path English SPK entries instead of 64-byte-path Chinese entries" OFF)
if(SOFT3D_SPK_ENGLISH_LAYOUT)
    target_compile_definitions(soft3d PUBLIC SOFT3D_SPK_ENGLISH_LAYOUT=1)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(soft3d PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(seven_days_game STATIC
    src/game/CameraController.cpp
    src/game/Boss.cpp
    src/game/DebugConsole.cpp
    src/game/Enemy.cpp
    src/game/GameData.cpp
    src/game/GameSI.cpp
    src/game/GameUiController.cpp
    src/game/License.cpp
    src/game/Lord.cpp
    src/game/MaidBully.cpp
    src/game/MapUnits.cpp
    src/game/MyGameUnitMgr.cpp
    src/game/NamedEnemies.cpp
    src/game/Player.cpp
    src/game/PlayerStates.cpp
    src/game/ResourceNames.cpp
    src/game/SaveGame.cpp
    src/game/Scene.cpp
    src/game/SpecialEnemies.cpp
    src/game/Sword.cpp
    src/game/Triggers.cpp
)
target_include_directories(seven_days_game PUBLIC src)
target_compile_features(seven_days_game PUBLIC cxx_std_17)
target_link_libraries(seven_days_game PUBLIC soft3d)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(seven_days_game PRIVATE -Wall -Wextra -Wpedantic)
endif()

option(SOFT3D_BUILD_APP "Build the SDL3 application shell" ON)
if(SOFT3D_BUILD_APP)
    set(SOFT3D_SDL3_LINKAGE "AUTO" CACHE STRING "SDL3 linkage: AUTO, SHARED, or STATIC")
    set_property(CACHE SOFT3D_SDL3_LINKAGE PROPERTY STRINGS AUTO SHARED STATIC)
    string(TOUPPER "${SOFT3D_SDL3_LINKAGE}" SOFT3D_SDL3_LINKAGE)
    if(NOT SOFT3D_SDL3_LINKAGE STREQUAL "AUTO" AND
       NOT SOFT3D_SDL3_LINKAGE STREQUAL "SHARED" AND
       NOT SOFT3D_SDL3_LINKAGE STREQUAL "STATIC")
        message(FATAL_ERROR "SOFT3D_SDL3_LINKAGE must be AUTO, SHARED, or STATIC")
    endif()

    find_package(SDL3 REQUIRED CONFIG)
    if(SOFT3D_SDL3_LINKAGE STREQUAL "STATIC")
        if(NOT TARGET SDL3::SDL3-static)
            message(FATAL_ERROR "Static SDL3 was requested, but SDL3::SDL3-static is unavailable")
        endif()
        set(SOFT3D_SDL3_TARGET SDL3::SDL3-static)
    elseif(SOFT3D_SDL3_LINKAGE STREQUAL "SHARED")
        if(NOT TARGET SDL3::SDL3-shared)
            message(FATAL_ERROR "Shared SDL3 was requested, but SDL3::SDL3-shared is unavailable")
        endif()
        set(SOFT3D_SDL3_TARGET SDL3::SDL3-shared)
    elseif(TARGET SDL3::SDL3-shared)
        set(SOFT3D_SDL3_TARGET SDL3::SDL3-shared)
    elseif(TARGET SDL3::SDL3-static)
        set(SOFT3D_SDL3_TARGET SDL3::SDL3-static)
    else()
        set(SOFT3D_SDL3_TARGET SDL3::SDL3)
    endif()
    message(STATUS "SDL3 target: ${SOFT3D_SDL3_TARGET}")

    add_executable(seven_days
        src/app/Application.cpp
        src/app/Movie.cpp
        src/app/Trace.cpp
        src/app/main.cpp
        src/platform/sdl/SdlAudioBackend.cpp
        src/platform/sdl/SdlClock.cpp
        src/platform/sdl/SdlInput.cpp
        src/platform/sdl/SdlVideoBackend.cpp
        src/platform/sdl/SdlVibrationBackend.cpp
    )
    target_include_directories(seven_days PRIVATE src)
    target_compile_features(seven_days PRIVATE cxx_std_17)
    target_link_libraries(seven_days PRIVATE seven_days_game ${SOFT3D_SDL3_TARGET})
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(seven_days PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_custom_command(TARGET seven_days POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
            "$<TARGET_FILE_DIR:seven_days>/res.spk"
        VERBATIM
    )
    if(WIN32 AND SOFT3D_SDL3_TARGET STREQUAL "SDL3::SDL3-shared")
        add_custom_command(TARGET seven_days POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:SDL3::SDL3-shared>"
                "$<TARGET_FILE_DIR:seven_days>/SDL3.dll"
            VERBATIM
        )
    endif()
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(soft3d_filepak_tests tests/test_s3dfilepak.cpp)
    target_link_libraries(soft3d_filepak_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_filepak_tests PRIVATE
        SOFT3D_TEST_ARCHIVE="${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_filepak_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_filepak COMMAND soft3d_filepak_tests)

    add_executable(soft3d_resmanager_tests tests/test_s3dresmanager.cpp)
    target_link_libraries(soft3d_resmanager_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_resmanager_tests PRIVATE
        SOFT3D_TEST_ARCHIVE="${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_resmanager_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_resmanager COMMAND soft3d_resmanager_tests)

    add_executable(soft3d_io_tests tests/test_s3dio.cpp)
    target_link_libraries(soft3d_io_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_io_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_io COMMAND soft3d_io_tests)

    add_executable(soft3d_image_tests tests/test_image.cpp)
    target_link_libraries(soft3d_image_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_image_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_image COMMAND soft3d_image_tests)

    add_executable(soft3d_stream_tests tests/test_stream.cpp)
    target_link_libraries(soft3d_stream_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_stream_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_stream_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_stream COMMAND soft3d_stream_tests)

    add_executable(soft3d_log_tests tests/test_s3dlog.cpp)
    target_link_libraries(soft3d_log_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_log_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_log COMMAND soft3d_log_tests)

    add_executable(soft3d_vidimpl_tests tests/test_vidimpl.cpp)
    target_link_libraries(soft3d_vidimpl_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_vidimpl_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_vidimpl COMMAND soft3d_vidimpl_tests)

    add_executable(soft3d_engine_tests tests/test_engine.cpp)
    target_link_libraries(soft3d_engine_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_engine_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_engine COMMAND soft3d_engine_tests)

    add_executable(soft3d_script_tests tests/test_script.cpp)
    target_link_libraries(soft3d_script_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_script_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_script_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_script COMMAND soft3d_script_tests)

    add_executable(soft3d_effect_tests tests/test_effects.cpp)
    target_link_libraries(soft3d_effect_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_effect_tests PRIVATE
        SOFT3D_TEST_ARCHIVE="${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_effect_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_effects COMMAND soft3d_effect_tests)

    add_executable(soft3d_math_tests tests/test_math.cpp)
    target_link_libraries(soft3d_math_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_math_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_math COMMAND soft3d_math_tests)

    add_executable(soft3d_geometry_tests tests/test_geometry.cpp)
    target_link_libraries(soft3d_geometry_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_geometry_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_geometry COMMAND soft3d_geometry_tests)

    add_executable(soft3d_sdk_resource_tests tests/test_sdk_resource.cpp)
    target_link_libraries(soft3d_sdk_resource_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_sdk_resource_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_sdk_resource_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_sdk_resource COMMAND soft3d_sdk_resource_tests)

    add_executable(soft3d_sdk_utility_tests tests/test_sdk_utility.cpp)
    target_link_libraries(soft3d_sdk_utility_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_sdk_utility_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_sdk_utility COMMAND soft3d_sdk_utility_tests)

    add_executable(soft3d_sdk_consumer_tests tests/test_sdk_consumer.cpp)
    target_link_libraries(soft3d_sdk_consumer_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_sdk_consumer_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_sdk_consumer COMMAND soft3d_sdk_consumer_tests)

    add_executable(soft3d_raster_tests tests/test_raster.cpp)
    target_link_libraries(soft3d_raster_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_raster_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_raster COMMAND soft3d_raster_tests)

    add_executable(soft3d_shader_tests tests/test_shaders.cpp)
    target_link_libraries(soft3d_shader_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_shader_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_shaders COMMAND soft3d_shader_tests)

    add_executable(soft3d_input_tests tests/test_input.cpp)
    target_link_libraries(soft3d_input_tests PRIVATE soft3d)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_input_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_input COMMAND soft3d_input_tests)

    add_executable(soft3d_bsp_tests tests/test_bsp.cpp)
    target_link_libraries(soft3d_bsp_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_bsp_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_bsp_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_bsp COMMAND soft3d_bsp_tests)

    add_executable(soft3d_unit_tests tests/test_units.cpp)
    target_link_libraries(soft3d_unit_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_unit_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_unit_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_units COMMAND soft3d_unit_tests)

    add_executable(soft3d_bsp_render_tests tests/test_bsprender.cpp)
    target_link_libraries(soft3d_bsp_render_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_bsp_render_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_bsp_render_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_bsp_render COMMAND soft3d_bsp_render_tests)

    add_executable(soft3d_spl_tests tests/test_spl.cpp)
    target_link_libraries(soft3d_spl_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_spl_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_spl_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_spl COMMAND soft3d_spl_tests)

    add_executable(soft3d_font_tests tests/test_font.cpp)
    target_link_libraries(soft3d_font_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_font_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_font_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_font COMMAND soft3d_font_tests)

    add_executable(soft3d_ui_tests tests/test_ui.cpp)
    target_link_libraries(soft3d_ui_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_ui_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_ui_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_ui COMMAND soft3d_ui_tests)

    add_executable(soft3d_menu_tests tests/test_menu.cpp)
    target_link_libraries(soft3d_menu_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_menu_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_menu_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_menu COMMAND soft3d_menu_tests)

    add_executable(soft3d_audio_tests tests/test_audio.cpp)
    target_link_libraries(soft3d_audio_tests PRIVATE soft3d)
    target_compile_definitions(soft3d_audio_tests PRIVATE
        SOFT3D_TEST_ARCHIVE="${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(soft3d_audio_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME soft3d_audio COMMAND soft3d_audio_tests)

    add_executable(game_camera_tests tests/test_game_camera.cpp)
    target_link_libraries(game_camera_tests PRIVATE seven_days_game)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_camera_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_camera COMMAND game_camera_tests)

    add_executable(game_data_tests tests/test_game_data.cpp)
    target_link_libraries(game_data_tests PRIVATE seven_days_game)
    target_compile_definitions(game_data_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_data_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_data COMMAND game_data_tests)

    add_executable(game_scene_tests tests/test_game_scene.cpp)
    target_link_libraries(game_scene_tests PRIVATE seven_days_game)
    target_compile_definitions(game_scene_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_scene_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_scene COMMAND game_scene_tests)

    add_executable(game_mapunit_tests tests/test_game_mapunits.cpp)
    target_link_libraries(game_mapunit_tests PRIVATE seven_days_game)
    target_compile_definitions(game_mapunit_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_mapunit_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_mapunits COMMAND game_mapunit_tests)

    add_executable(game_trigger_tests tests/test_game_triggers.cpp)
    target_link_libraries(game_trigger_tests PRIVATE seven_days_game)
    target_compile_definitions(game_trigger_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_trigger_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_triggers COMMAND game_trigger_tests)

    add_executable(game_player_tests tests/test_game_player.cpp)
    target_link_libraries(game_player_tests PRIVATE seven_days_game)
    target_compile_definitions(game_player_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_player_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_player COMMAND game_player_tests)

    add_executable(game_enemy_tests tests/test_game_enemy.cpp)
    target_link_libraries(game_enemy_tests PRIVATE seven_days_game)
    target_compile_definitions(game_enemy_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_enemy_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_enemy COMMAND game_enemy_tests)

    add_executable(game_ui_tests tests/test_game_ui.cpp)
    target_link_libraries(game_ui_tests PRIVATE seven_days_game)
    target_compile_definitions(game_ui_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_ui_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_ui COMMAND game_ui_tests)

    add_executable(game_integration_tests tests/test_game_integration.cpp)
    target_link_libraries(game_integration_tests PRIVATE seven_days_game)
    target_compile_definitions(game_integration_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_integration_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_integration COMMAND game_integration_tests)

    add_executable(game_save_tests tests/test_game_save.cpp)
    target_link_libraries(game_save_tests PRIVATE seven_days_game)
    target_compile_definitions(game_save_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_save_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_save COMMAND game_save_tests)

    add_executable(game_license_tests tests/test_game_license.cpp)
    target_link_libraries(game_license_tests PRIVATE seven_days_game)
    target_compile_definitions(game_license_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(game_license_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME game_license COMMAND game_license_tests)

    add_executable(seven_days_movie_tests
        tests/test_movie.cpp
        src/app/Movie.cpp
        src/app/Trace.cpp
    )
    target_link_libraries(seven_days_movie_tests PRIVATE seven_days_game)
    target_compile_definitions(seven_days_movie_tests PRIVATE
        SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
    )
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(seven_days_movie_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME seven_days_movie COMMAND seven_days_movie_tests)

    if(TARGET seven_days)
        add_executable(soft3d_sdl_audio_tests
            tests/test_sdlaudio.cpp
            src/platform/sdl/SdlAudioBackend.cpp
        )
        target_link_libraries(soft3d_sdl_audio_tests PRIVATE soft3d ${SOFT3D_SDL3_TARGET})
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(soft3d_sdl_audio_tests PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        add_test(NAME soft3d_sdl_audio COMMAND soft3d_sdl_audio_tests)
        set_tests_properties(soft3d_sdl_audio PROPERTIES
            ENVIRONMENT "SDL_AUDIODRIVER=dummy")

        add_executable(soft3d_sdl_input_tests
            tests/test_sdlinput.cpp
            src/platform/sdl/SdlInput.cpp
        )
        target_link_libraries(soft3d_sdl_input_tests PRIVATE soft3d ${SOFT3D_SDL3_TARGET})
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(soft3d_sdl_input_tests PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        add_test(NAME soft3d_sdl_input COMMAND soft3d_sdl_input_tests)

        add_executable(game_sdl_input_tests
            tests/test_sdl_input_game.cpp
            src/platform/sdl/SdlInput.cpp
        )
        target_link_libraries(game_sdl_input_tests PRIVATE seven_days_game ${SOFT3D_SDL3_TARGET})
        target_compile_definitions(game_sdl_input_tests PRIVATE
            SOFT3D_TEST_ARCHIVE=u"${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk"
        )
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(game_sdl_input_tests PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        add_test(NAME game_sdl_input COMMAND game_sdl_input_tests)

        add_executable(soft3d_sdl_video_tests
            tests/test_sdlvideo.cpp
            src/platform/sdl/SdlVideoBackend.cpp
        )
        target_link_libraries(soft3d_sdl_video_tests PRIVATE soft3d ${SOFT3D_SDL3_TARGET})
        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            target_compile_options(soft3d_sdl_video_tests PRIVATE -Wall -Wextra -Wpedantic)
        endif()
        add_test(NAME soft3d_sdl_video COMMAND soft3d_sdl_video_tests)
        set_tests_properties(soft3d_sdl_video PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy")

        set(SOFT3D_TEST_APPLICATION_ARCHIVE "${CMAKE_CURRENT_SOURCE_DIR}/src/resources/res.spk")
        add_test(NAME seven_days_smoke
            COMMAND seven_days --frames 3 --renderer software --no-audio)
        set_tests_properties(seven_days_smoke PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/tests")
        add_test(NAME seven_days_landscape_smoke
            COMMAND seven_days --frames 3 --renderer software --no-audio --orientation landscape
                --resources "${SOFT3D_TEST_APPLICATION_ARCHIVE}")
        set_tests_properties(seven_days_landscape_smoke PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy")
        add_test(NAME seven_days_portrait_smoke
            COMMAND seven_days --frames 3 --renderer software --no-audio --orientation portrait
                --resources "${SOFT3D_TEST_APPLICATION_ARCHIVE}")
        set_tests_properties(seven_days_portrait_smoke PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy")
        add_test(NAME seven_days_audio_smoke
            COMMAND seven_days --frames 3 --renderer software
                --resources "${SOFT3D_TEST_APPLICATION_ARCHIVE}")
        set_tests_properties(seven_days_audio_smoke PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
        add_test(NAME seven_days_new_game_smoke
            COMMAND seven_days --new-game --frames 83 --renderer software --no-audio
                --orientation landscape --resources "${SOFT3D_TEST_APPLICATION_ARCHIVE}")
        set_tests_properties(seven_days_new_game_smoke PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy"
            PASS_REGULAR_EXPRESSION "New game: day 1, map 2008, progress 100")
        add_test(NAME seven_days_movie_smoke
            COMMAND "${CMAKE_COMMAND}"
                -DSEVEN_DAYS=$<TARGET_FILE:seven_days>
                -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/test-work/seven_days_movie_smoke/artifacts
                -DRESOURCE_ARCHIVE=${SOFT3D_TEST_APPLICATION_ARCHIVE}
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_movie_application.cmake")
        set_tests_properties(seven_days_movie_smoke PROPERTIES
            ENVIRONMENT "SDL_VIDEODRIVER=dummy;SDL_AUDIODRIVER=dummy")
    endif()

    get_property(SOFT3D_TESTS DIRECTORY PROPERTY TESTS)
    foreach(SOFT3D_TEST IN LISTS SOFT3D_TESTS)
        set(SOFT3D_TEST_WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test-work/${SOFT3D_TEST}")
        file(MAKE_DIRECTORY "${SOFT3D_TEST_WORKING_DIRECTORY}")
        set_tests_properties(${SOFT3D_TEST} PROPERTIES
            WORKING_DIRECTORY "${SOFT3D_TEST_WORKING_DIRECTORY}")
    endforeach()
endif()
