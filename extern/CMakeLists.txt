include(FetchContent)

if (TOASTER_USE_RPMALLOC)
#rpmalloc ---
FetchContent_Declare(
		rpmalloc
		URL https://github.com/mjansson/rpmalloc/archive/refs/heads/develop.zip
)
FetchContent_MakeAvailable(rpmalloc)

add_library(rpmalloc SHARED)
add_library(rpmalloc::rpmalloc ALIAS rpmalloc)

if (LINUX)
	find_package(Threads REQUIRED)
	target_link_libraries(rpmalloc PRIVATE Threads::Threads)
endif()

target_sources(rpmalloc PRIVATE "${rpmalloc_SOURCE_DIR}/rpmalloc/rpmalloc.c")
target_include_directories(rpmalloc PUBLIC
		$<BUILD_INTERFACE:${rpmalloc_SOURCE_DIR}>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

target_compile_definitions(rpmalloc PRIVATE
		"ENABLE_STATISTICS=1"
		"ENABLE_ASSERTS=0"
)

set_target_properties(rpmalloc PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

tst_add_default_compile_definitions(rpmalloc)
tst_add_default_compile_options(rpmalloc)

if (TOASTER_INSTALL)
	install(TARGETS rpmalloc
			EXPORT ToasterTargets
			RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
			LIBRARY DESTINATION ${CMAKE_INSTALL_BINDIR}
			ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	)
	install(DIRECTORY ${rpmalloc_SOURCE_DIR}/rpmalloc DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
			PATTERN "*.c" EXCLUDE
			PATTERN "rpnew.h" EXCLUDE # This can only be included in one source file
	)
endif ()
#rpmalloc ---

endif()

#stb ---
add_subdirectory(stb)
#stb ---

#fmt ---
set(FMT_INSTALL ON CACHE BOOL "" FORCE)
set(FMT_TEST OFF CACHE BOOL "" FORCE)
set(FMT_MODULE OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
		fmt
		URL https://github.com/fmtlib/fmt/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(fmt)
#fmt ---

#Vulkan Headers ---
set(VULKAN_HEADERS_ENABLE_MODULE OFF CACHE BOOL "" FORCE)
set(VULKAN_HEADERS_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
		vulkan_headers
		URL https://github.com/KhronosGroup/Vulkan-Headers/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(vulkan_headers)
set(VULKAN_HEADERS_INSTALL_DIR ${vulkan_headers_SOURCE_DIR})
#Vulkan Headers ---


#Vma Headers ---
set(VMA_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
		vma_headers
		URL https://github.com/GPUOpen-LibrariesAndSDKs/VulkanMemoryAllocator/archive/refs/heads/master.zip
)
FetchContent_MakeAvailable(vma_headers)
#Vma Headers ---

#Volk ---
FetchContent_Declare(
		volk
		URL https://github.com/zeux/volk/archive/refs/heads/master.zip
)
FetchContent_MakeAvailable(volk)
target_compile_definitions(volk PUBLIC "$<$<PLATFORM_ID:Windows>:VK_USE_PLATFORM_WIN32_KHR>" "$<$<PLATFORM_ID:Linux>:VK_USE_PLATFORM_WAYLAND_KHR>")
#Volk ---

#GLFW ---
set(GLFW_INSTALL ON CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
FetchContent_Declare(
		glfw
		URL https://github.com/glfw/glfw/archive/refs/heads/master.zip
)
FetchContent_MakeAvailable(glfw)
#GLFW ---

##KTX ---
#set(KTX_FEATURE_TESTS OFF CACHE BOOL "" FORCE)
#set(KTX_FEATURE_JS OFF CACHE BOOL "" FORCE)
#set(KTX_FEATURE_TOOLS OFF CACHE BOOL "" FORCE)
#FetchContent_Declare(
#		ktx
#		GIT_REPOSITORY https://github.com/KhronosGroup/KTX-Software.git
#		GIT_TAG main
#)
#FetchContent_MakeAvailable(ktx)
##KTX ---
