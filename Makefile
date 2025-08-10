# Компилятор и флаги
CC = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -fPIC
LDFLAGS = -lpthread

# Пути
SRC_DIR = source
HDR_DIR = header_file
BIN_DIR = bin

# Исходники
SRCS = $(wildcard $(SRC_DIR)/*.cpp)

# Разделение: библиотека и main
LIB_SRCS = $(filter-out $(SRC_DIR)/source.cpp, $(SRCS))
APP_SRCS = $(SRC_DIR)/source.cpp

# Объектные файлы
LIB_OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BIN_DIR)/%.o, $(LIB_SRCS))
APP_OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BIN_DIR)/%.o, $(APP_SRCS))

# Цели
LIBRARY = $(BIN_DIR)/liblogger.so
APP = $(BIN_DIR)/app

# Сборка всего
all: $(LIBRARY) $(APP)
	@echo "Введите пример: ./bin/app list.txt (*.txt) DEBUG | INFO | ERROR"
	@echo "Одна из вариаций :   ./bin/app filename.txt INFO"

# Сборка библиотеки
$(LIBRARY): $(LIB_OBJS)
	@mkdir -p $(BIN_DIR) 
	$(CC) -shared -o $@ $^

# Сборка приложения
$(APP): $(APP_OBJS) $(LIBRARY)
	@mkdir -p $(BIN_DIR) 
	$(CC) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

# Компиляция .o файлов
$(BIN_DIR)/%.o: $(SRC_DIR)/%.cpp $(HDR_DIR)/logger.h
	@mkdir -p $(BIN_DIR) 
	$(CC) $(CXXFLAGS) -I$(HDR_DIR) -c $< -o $@

# Очистка
clean:
	@rm -rf $(BIN_DIR)/*.so $(BIN_DIR)/*.o $(BIN_DIR)/app
