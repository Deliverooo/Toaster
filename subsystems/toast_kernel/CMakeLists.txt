set(KERNEL_SRC
		${CMAKE_CURRENT_SOURCE_DIR}/src/input.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/src/window.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/src/camera.cpp
)

if (TST_BUILD_SHARED_LIBS)
	add_library(ToastKernel SHARED)
else ()
	add_library(ToastKernel STATIC)
endif ()

add_library(Toaster::ToastKernel ALIAS ToastKernel)

target_include_directories(ToastKernel PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

target_sources(ToastKernel PRIVATE ${KERNEL_SRC})

target_link_libraries(ToastKernel PUBLIC Toaster::ToastRender)
target_link_libraries(ToastKernel PRIVATE dwmapi glfw)

if (TST_BUILD_SHARED_LIBS)
	target_compile_definitions(ToastKernel PUBLIC TST_KERNEL_BUILD_DLL)
	target_compile_definitions(ToastKernel PRIVATE TST_KERNEL_DLL_EXPORT)
endif ()

tst_add_default_compile_definitions(ToastKernel)
tst_add_default_compile_options(ToastKernel)

if (TOASTER_INSTALL)
	install(TARGETS ToastKernel
			EXPORT ToasterTargets
			RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
			LIBRARY DESTINATION ${CMAKE_INSTALL_BINDIR}
			ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	)
	install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
endif ()