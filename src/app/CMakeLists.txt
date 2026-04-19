qt_add_executable(appLTransport
    main.cpp
    notification/notification_service.h
    notification/notification_service.cpp
    app_context.h
)

set_target_properties(appLTransport PROPERTIES
          QT_ANDROID_PACKAGE_SOURCE_DIR ${CMAKE_SOURCE_DIR}/android)


qt_add_qml_module(appLTransport
    URI LTransport
    QML_FILES
        Main.qml
        RoutesPage.qml
        StopsPage.qml
        ForecastPage.qml
    SOURCES
        settings/app_settings.h
        settings/app_settings.cpp
        forecast_model/forecast_info.h
        forecast_model/forecast_list_model.h
        forecast_model/forecast_list_model.cpp
        stop_list_model/stop_info.cpp
        stop_list_model/stop_info.h
        stop_list_model/stop_list_model.h
        stop_list_model/stop_list_model.cpp
        routes_model/route.cpp
        routes_model/route.h
        routes_model/route_list_model.h
        routes_model/route_list_model.cpp
        api/api_client.h
        api/api_client.cpp
        api/details/forecast_parser.h
        api/details/forecast_parser.cpp
        api/details/routes_parser.h
        api/details/routes_parser.cpp
        api/details/stop_list_parser.h
        api/details/stop_list_parser.cpp
        app_model.h
        app_model.cpp
)

set_target_properties(appLTransport PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appLTransport
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(${ANDROID_OPENSSL_DIR}/android_openssl.cmake)
add_android_openssl_libraries(appLTransport)


target_link_libraries(appLTransport
    PRIVATE Qt6::Quick
)

target_include_directories(appLTransport PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} routes_model stop_list_model forecast_model settings)

include(GNUInstallDirs)
install(TARGETS appLTransport
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
