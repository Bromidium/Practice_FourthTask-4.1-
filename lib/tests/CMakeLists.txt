# Каждый .c файл — отдельный тест

# Находим все .c файлы в текущей папке (кроме CMakeLists.txt)
file(GLOB TEST_SOURCES "*.c")

foreach(test_source ${TEST_SOURCES})
    # Получаем имя файла без расширения (например, test_list)
    get_filename_component(test_name ${test_source} NAME_WE)
    
    # Создаём исполняемый файл для теста
    add_executable(${test_name} ${test_source})
    
    # Линкуем с библиотекой app_lib и фреймворком unity
    target_link_libraries(${test_name} app_lib unity)
    
    # Добавляем пути к заголовкам (чтобы тесты видели list.h и т.д.)
    target_include_directories(${test_name} PRIVATE ${CMAKE_SOURCE_DIR}/lib/include)
    
    # Регистрируем тест для ctest
    add_test(NAME ${test_name} COMMAND ${test_name})
    
    # (Опционально) для отладки можно добавить определение UNITY_OUTPUT_COLOR
    target_compile_definitions(${test_name} PRIVATE UNITY_OUTPUT_COLOR)
endforeach()