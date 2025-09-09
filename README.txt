my-project/
├── CMakeLists.txt              # или Makefile
├── README.md
├── LICENSE
├── docs/                       # документация
├── include/                    # публичные заголовочные файлы
│   └── mylib/
│       ├── class_a.h
│       └── class_b.h
├── src/                        # исходные файлы
│   ├── main.cpp
│   ├── class_a.cpp
│   ├── class_b.cpp
│   └── internal/              # внутренние реализации
│       └── helper.cpp
├── test/                       # тесты
│   ├── test_class_a.cpp
│   └── test_class_b.cpp
├── third_party/               # внешние зависимости
└── build/                     # директория для сборки
