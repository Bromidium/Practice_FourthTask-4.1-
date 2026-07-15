# Собираем все исходники из src/ (list.c, string_list.c, sort_string_list.c)
get_all_sources("${CMAKE_CURRENT_SOURCE_DIR}/src" LIB_SOURCES)

# Создаём статическую библиотеку
add_library(app_lib ${LIB_SOURCES})

# Подключаем папку с заголовочными файлами (include/)
target_include_directories(app_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Если нужна динамическая библиотека (опционально)
if(BUILD_SHARED_LIBS)
    # set_target_properties(app_lib PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()

# Тесты (если нужны)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()