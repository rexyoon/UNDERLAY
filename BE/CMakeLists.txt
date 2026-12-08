cmake_minimum_required(VERSION 3.25)

project(underlay VERSION 0.1.0 LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─────────────────────────────────────────────────────────────
# 타이핑 모드 지원
# C++ 파일은 사용자가 하나씩 친다. 아직 없는 파일이 있는 타깃은 건너뛰고,
# 새 .cpp/.h가 생기면 다음 빌드 때 CMake가 자동으로 다시 구성되게 한다.
# ─────────────────────────────────────────────────────────────
file(GLOB_RECURSE UNDERLAY_WATCHED_FILES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/src/*.h
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.h
)

# files 중 디스크에 없는 것을 out_var에 모은다
function(underlay_missing_files out_var)
    set(missing "")
    foreach(f IN LISTS ARGN)
        if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${f})
            list(APPEND missing ${f})
        endif()
    endforeach()
    set(${out_var} "${missing}" PARENT_SCOPE)
endfunction()

# 모든 UNDERLAY 타깃이 공유하는 컴파일 옵션 (CLAUDE.md "C++ 코드 규칙")
add_library(underlay_options INTERFACE)
target_compile_options(underlay_options INTERFACE $<$<COMPILE_LANGUAGE:CXX>:/W4 /permissive- /utf-8>)
target_compile_definitions(underlay_options INTERFACE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    UNICODE
    _UNICODE
)

find_package(spdlog CONFIG REQUIRED)
find_package(GTest CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

# ── underlay_core: 앱과 테스트가 함께 쓰는 정적 라이브러리 ──
set(UNDERLAY_CORE_FILES
    src/core/Log.h
    src/core/Log.cpp
    src/core/ThrowIfFailed.h
    src/core/StringConvert.h
    src/core/StringConvert.cpp
    src/core/Win32Handle.h
    src/core/CommandQueue.h
    src/core/Paths.h
    src/core/Paths.cpp
    src/core/FileWatcher.h
    src/core/FileWatcher.cpp
)
underlay_missing_files(core_missing ${UNDERLAY_CORE_FILES})
if(core_missing)
    message(STATUS "[타이핑 모드] underlay_core 건너뜀 — 아직 없는 파일: ${core_missing}")
else()
    add_library(underlay_core STATIC ${UNDERLAY_CORE_FILES})
    target_include_directories(underlay_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(underlay_core
        PUBLIC underlay_options spdlog::spdlog
        PRIVATE Shell32 Ole32
    )
    # Debug 빌드는 배경 패키지를 FE/wallpapers 원본에서 바로 읽는다 (core::WallpaperDir, ADR 006)
    get_filename_component(UNDERLAY_FE_WALLPAPERS "${CMAKE_CURRENT_SOURCE_DIR}/../FE/wallpapers" ABSOLUTE)
    target_compile_definitions(underlay_core PRIVATE
        $<$<CONFIG:Debug>:UNDERLAY_DEV_WALLPAPER_DIR="${UNDERLAY_FE_WALLPAPERS}">)
endif()

# ── underlay_desktop: 바탕화면 구조 감지·붙이기 (감지 로직은 테스트도 쓴다) ──
set(UNDERLAY_DESKTOP_FILES
    src/desktop/IWindowTree.h
    src/desktop/LayoutDetector.h
    src/desktop/LayoutDetector.cpp
    src/desktop/Win32WindowTree.h
    src/desktop/Win32WindowTree.cpp
    src/desktop/DesktopHost.h
    src/desktop/DesktopHost.cpp
    src/desktop/DesktopHostCheck.cpp
)
underlay_missing_files(desktop_missing ${UNDERLAY_DESKTOP_FILES})
if(desktop_missing OR NOT TARGET underlay_core)
    message(STATUS "[타이핑 모드] underlay_desktop 건너뜀 — 아직 없는 파일: ${desktop_missing}")
else()
    add_library(underlay_desktop STATIC ${UNDERLAY_DESKTOP_FILES})
    target_link_libraries(underlay_desktop PUBLIC underlay_core)
endif()

# ── underlay_monitor: 모니터 목록·DPI (VirtualScreen은 순수 로직이라 테스트도 쓴다) ──
set(UNDERLAY_MONITOR_FILES
    src/monitor/MonitorInfo.h
    src/monitor/VirtualScreen.h
    src/monitor/VirtualScreen.cpp
    src/monitor/MonitorManager.h
    src/monitor/MonitorManager.cpp
    src/monitor/MonitorWindow.h
    src/monitor/MonitorWindow.cpp
)
underlay_missing_files(monitor_missing ${UNDERLAY_MONITOR_FILES})
if(monitor_missing OR NOT TARGET underlay_core)
    message(STATUS "[타이핑 모드] underlay_monitor 건너뜀 — 아직 없는 파일: ${monitor_missing}")
else()
    add_library(underlay_monitor STATIC ${UNDERLAY_MONITOR_FILES})
    # Shcore: GetDpiForMonitor (Windows SDK 기본 라이브러리)
    target_link_libraries(underlay_monitor PUBLIC underlay_core PRIVATE Shcore)
endif()

# ── underlay_library: 패키지 읽기·검증 (순수 로직 — Windows 헤더 없음, 테스트도 쓴다) ──
# render가 이 타깃을 링크하므로 render보다 먼저 정의한다
set(UNDERLAY_LIBRARY_FILES
    src/library/PropertyValue.h
    src/library/Package.h
    src/library/Package.cpp
    src/library/PackageJson.h
    src/library/PropertyParse.cpp
    src/library/PropertyLayout.h
    src/library/PropertyLayout.cpp
    src/library/PackageLoader.h
    src/library/PackageLoader.cpp
)
underlay_missing_files(library_missing ${UNDERLAY_LIBRARY_FILES})
if(library_missing OR NOT TARGET underlay_core)
    message(STATUS "[타이핑 모드] underlay_library 건너뜀 — 아직 없는 파일: ${library_missing}")
else()
    add_library(underlay_library STATIC ${UNDERLAY_LIBRARY_FILES})
    target_include_directories(underlay_library PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
    # json은 Package.cpp 안에서만 쓴다 → PRIVATE (헤더를 include하는 쪽은 json을 몰라도 된다)
    # core: PackageLoader가 폴더 이름을 UTF-8로 바꿀 때 StringConvert를 쓴다 (Windows 헤더는 include하지 않는다)
    target_link_libraries(underlay_library PUBLIC underlay_options
                                           PRIVATE nlohmann_json::nlohmann_json underlay_core)
endif()

# ── underlay_render: Direct3D 장치·스왑체인·렌더 스레드 (장치 컨텍스트는 렌더 스레드만 만진다) ──
set(UNDERLAY_RENDER_FILES
    src/render/Device.h
    src/render/Device.cpp
    src/render/SwapTarget.h
    src/render/SwapTarget.cpp
    src/render/RenderCommand.h
    src/render/RenderThread.h
    src/render/RenderThread.cpp
    src/render/ShaderCompiler.h
    src/render/ShaderCompiler.cpp
    src/render/FullscreenPass.h
    src/render/FullscreenPass.cpp
    src/render/DebugOverlay.h
    src/render/DebugOverlay.cpp
)
# wallpaper: RenderThread가 배경을 쓰고 배경이 render의 셰이더 컴파일을 쓰므로, 고리를 피하려고 같은 타깃에 넣는다
# (폴더·네임스페이스는 underlay::wallpaper로 따로)
set(UNDERLAY_WALLPAPER_FILES
    src/wallpaper/FrameInput.h
    src/wallpaper/FrameConstants.h
    src/wallpaper/IWallpaper.h
    src/wallpaper/ShaderWallpaper.h
    src/wallpaper/ShaderWallpaper.cpp
)
# FrameConstantsTest는 순수 헤더 두 개만 있으면 된다
underlay_missing_files(wallpaper_headers_missing src/wallpaper/FrameInput.h src/wallpaper/FrameConstants.h)
list(APPEND UNDERLAY_RENDER_FILES ${UNDERLAY_WALLPAPER_FILES})
underlay_missing_files(render_missing ${UNDERLAY_RENDER_FILES})
if(render_missing OR NOT TARGET underlay_core OR NOT TARGET underlay_monitor OR NOT TARGET underlay_library)
    message(STATUS "[타이핑 모드] underlay_render 건너뜀 — 아직 없는 파일: ${render_missing}")
else()
    add_library(underlay_render STATIC ${UNDERLAY_RENDER_FILES})
    # library·monitor: RenderCommand.h(공개 헤더)가 Package·Rect를 쓰므로 PUBLIC
    # d3d11·dxgi·d3dcompiler: Windows SDK 기본 라이브러리 (vcpkg 의존성 아님)
    # imgui: DebugOverlay.cpp 안에서만 쓴다 → PRIVATE (DebugOverlay.h는 ImGui를 include하지 않는다)
    target_link_libraries(underlay_render PUBLIC underlay_core underlay_library underlay_monitor
                                          PRIVATE d3d11 dxgi d3dcompiler imgui::imgui)
endif()

# ── underlay.exe: Win32 앱 ──
set(UNDERLAY_APP_FILES
    src/app/SingleInstance.h
    src/app/SingleInstance.cpp
    src/app/TrayIcon.h
    src/app/TrayIcon.cpp
    src/app/App.h
    src/app/App.cpp
    src/app/AppMessages.cpp
    src/app/Main.cpp
)
underlay_missing_files(app_missing ${UNDERLAY_APP_FILES})
if(app_missing OR NOT TARGET underlay_desktop OR NOT TARGET underlay_monitor OR NOT TARGET underlay_render)
    message(STATUS "[타이핑 모드] underlay.exe 건너뜀 — 아직 없는 파일: ${core_missing};${desktop_missing};${monitor_missing};${render_missing};${app_missing}")
else()
    add_executable(underlay WIN32
        ${UNDERLAY_APP_FILES}
        resources/app.rc
        resources/app.manifest
    )
    target_include_directories(underlay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/resources)
    target_link_libraries(underlay PRIVATE underlay_desktop underlay_monitor underlay_render)

    # 셰이더(.hlsl, 프렐류드 .hlsli)는 실행 중에 컴파일한다 → 빌드할 때마다 underlay.exe 옆 shaders\ 로 바뀐 파일만 복사
    file(GLOB UNDERLAY_SHADER_FILES CONFIGURE_DEPENDS
        ${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.hlsl
        ${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.hlsli)
    add_custom_target(underlay_shaders ALL
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:underlay>/shaders
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${UNDERLAY_SHADER_FILES} $<TARGET_FILE_DIR:underlay>/shaders
        SOURCES ${UNDERLAY_SHADER_FILES}
        COMMENT "Copying shaders next to underlay.exe"
    )
    add_dependencies(underlay underlay_shaders)
endif()

# ── underlay_spike.exe: Phase 1 검증 스파이크 (D3D 스왑체인이 바탕화면에 보이는지). 평소엔 꺼 둔다 ──
# 켜기: cmake --preset windows-debug -DUNDERLAY_BUILD_SPIKE=ON
option(UNDERLAY_BUILD_SPIKE "Build the Phase 1 Direct3D spike (underlay_spike.exe)" OFF)
if(UNDERLAY_BUILD_SPIKE)
    underlay_missing_files(spike_missing src/spike/D3DSpike.cpp)
    if(spike_missing OR NOT TARGET underlay_desktop)
        message(STATUS "[타이핑 모드] underlay_spike 건너뜀 — 아직 없는 파일: ${spike_missing}")
    else()
        add_executable(underlay_spike WIN32 src/spike/D3DSpike.cpp resources/app.manifest)
        # d3d11·dxgi: Windows SDK 기본 라이브러리 (vcpkg 의존성 아님)
        target_link_libraries(underlay_spike PRIVATE underlay_desktop d3d11 dxgi)
    endif()
endif()

# ── underlay_tests: GoogleTest ──
enable_testing()
include(GoogleTest)

set(UNDERLAY_TEST_FILES
    tests/SmokeTest.cpp
)
# underlay_core가 있어야 빌드되는 테스트
set(UNDERLAY_CORE_TEST_FILES
    tests/StringConvertTest.cpp
    tests/CommandQueueTest.cpp
    tests/FileWatcherTest.cpp
)
# underlay_desktop이 있어야 빌드되는 테스트
set(UNDERLAY_DESKTOP_TEST_FILES
    tests/FakeWindowTree.h
    tests/LayoutDetectorTest.cpp
)
# underlay_monitor가 있어야 빌드되는 테스트
set(UNDERLAY_MONITOR_TEST_FILES
    tests/VirtualScreenTest.cpp
)
# underlay_library가 있어야 빌드되는 테스트
set(UNDERLAY_LIBRARY_TEST_FILES
    tests/PackageTest.cpp
    tests/PropertyLayoutTest.cpp
    tests/PackageLoaderTest.cpp
)
if(TARGET underlay_core)
    list(APPEND UNDERLAY_TEST_FILES ${UNDERLAY_CORE_TEST_FILES})
endif()
if(TARGET underlay_desktop)
    list(APPEND UNDERLAY_TEST_FILES ${UNDERLAY_DESKTOP_TEST_FILES})
endif()
if(TARGET underlay_monitor)
    list(APPEND UNDERLAY_TEST_FILES ${UNDERLAY_MONITOR_TEST_FILES})
endif()
if(TARGET underlay_library)
    list(APPEND UNDERLAY_TEST_FILES ${UNDERLAY_LIBRARY_TEST_FILES})
endif()
# wallpaper 헤더(순수 — 링크할 것 없음)가 다 있으면 빌드되는 테스트
if(NOT wallpaper_headers_missing AND TARGET underlay_core)
    list(APPEND UNDERLAY_TEST_FILES tests/FrameConstantsTest.cpp)
endif()
add_executable(underlay_tests ${UNDERLAY_TEST_FILES})
target_include_directories(underlay_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/tests)
target_link_libraries(underlay_tests PRIVATE underlay_options GTest::gtest_main)
if(TARGET underlay_desktop)
    target_link_libraries(underlay_tests PRIVATE underlay_desktop)
elseif(TARGET underlay_core)
    target_link_libraries(underlay_tests PRIVATE underlay_core)
endif()
if(TARGET underlay_monitor)
    target_link_libraries(underlay_tests PRIVATE underlay_monitor)
endif()
if(TARGET underlay_library)
    target_link_libraries(underlay_tests PRIVATE underlay_library)
endif()
# 테스트 목록은 ctest 실행 때 읽는다 (빌드 직후엔 vcpkg DLL 복사 전일 수 있어서)
gtest_discover_tests(underlay_tests DISCOVERY_MODE PRE_TEST)
