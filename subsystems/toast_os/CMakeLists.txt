set(SRC
		${CMAKE_CURRENT_SOURCE_DIR}/src/console.cpp
)

add_library(ToastOS SHARED)
add_library(Toaster::ToastOS ALIAS ToastOS)

target_include_directories(ToastOS PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

target_sources(ToastOS PRIVATE ${SRC})

target_link_libraries(ToastOS PRIVATE dwmapi uxtheme)

target_compile_definitions(ToastOS PUBLIC TST_OS_BUILD_DLL)
target_compile_definitions(ToastOS PRIVATE TST_OS_DLL_EXPORT)

tst_add_default_compile_definitions(ToastOS)
tst_add_default_compile_options(ToastOS)

if (TOASTER_INSTALL)
	install(TARGETS ToastOS
			EXPORT ToasterTargets
			RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
			LIBRARY DESTINATION ${CMAKE_INSTALL_BINDIR}
			ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	)
	install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
endif ()