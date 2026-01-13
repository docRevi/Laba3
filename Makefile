CXX = /usr/bin/g++
# Основные флаги компилятора (без флагов покрытия)
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -O0 -g
# Флаги для сборки с покрытием (использовать clang/llvm toolchain)
COVERAGE_FLAGS = -fprofile-instr-generate -fcoverage-mapping

# Флаги покрытия для GCC (gcov/lcov)
GCC_COVERAGE_FLAGS = -fprofile-arcs -ftest-coverage

# Команда для открытия html-отчёта (xdg-open на Linux, open на macOS, fallback - echo)
OPEN_CMD := $(shell if command -v xdg-open >/dev/null 2>&1; then echo xdg-open; elif command -v open >/dev/null 2>&1; then echo open; else echo echo; fi)

# --------------------
# Источники проекта
# --------------------
SRC := $(shell find sd -type f -name "*.cpp")

# --------------------
# Google Test
# --------------------
GTEST_TESTS :=
GTEST_INCLUDE := -I./sd
GTEST_LIBS :=

# --------------------
# Boost Test
# --------------------
BOOST_TESTS := $(shell find tests/boost -type f -name "*.cpp")
BOOST_INCLUDE := -I./sd -I/usr/include
BOOST_LIB := -lboost_unit_test_framework

.PHONY: all lint build run coverage gtest gtest_coverage boost boost_coverage catch catch_coverage clean

# --------------------
# Основные цели
# --------------------
all:
	@echo "Цели: lint, boost, boost_coverage"

# --------------------
# Линтинг
# --------------------
lint:
	@echo "🔍 Запуск clang-tidy..."
	@rm -f lint.log
	@for file in $(SRC) $(BOOST_TESTS); do \
		echo "→ Проверка $$file"; \
		clang-tidy "$$file" -- -std=c++17 -I. >> lint.log 2>&1 || true; \
	done
	@echo "✅ Линтинг завершён. Просмотреть: cat lint.log"

# --------------------
# Сборка основного приложения
# --------------------
main: main.cpp $(SRC)
	$(CXX) $(CXXFLAGS) main.cpp $(SRC) -o main

run: main
	./main

# --------------------
# Тестирование с Google Test
# --------------------
gtest:
	@echo "🧪 Компиляция и запуск Google Test..."
	$(CXX) $(CXXFLAGS) $(GTEST_INCLUDE) $(SRC) $(GTEST_TESTS) -o runGTests $(GTEST_LIBS)
	@echo "🚀 Запуск Google Test..."
	./runGTests

gtest_coverage:
	@echo "🧪 Компиляция и запуск Google Test с покрытием (clang/llvm)..."
	@echo "Сборка: $(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(GTEST_INCLUDE) $(SRC) $(GTEST_TESTS) -o runGTests $(GTEST_LIBS)"
	# Удалим старые .profraw/.profdata чтобы избежать несовместимости
	rm -f coverage.profraw coverage.profdata || true
	$(CXX) $(CXXFLAGS) $(COVERAGE_FLAGS) $(GTEST_INCLUDE) $(SRC) $(GTEST_TESTS) -o runGTests $(GTEST_LIBS)
	@echo "🚀 Запуск тестов (заполнит профили)..."
	./runGTests || true
	@echo "📝 Сбор данных для покрытия..."
	# Собираем профили
	llvm-profdata merge -output=coverage.profdata coverage*.profraw || true
	# Генерируем html (игнорируем отсутствующие)
	llvm-cov show ./runGTests -instr-profile=coverage.profdata -format=html -output-dir=coverage_report || true
	@echo "✅ Google Test coverage (clang/llvm) готов. Открыть: $(OPEN_CMD) coverage_report/index.html"

# --------------------
# Тестирование с Boost Test
# --------------------
boost:
	@echo "🧪 Компиляция Boost тестов..."
	$(CXX) $(CXXFLAGS) $(BOOST_INCLUDE) $(SRC) $(BOOST_TESTS) -o runBoostTests $(BOOST_LIB)
	@echo "🚀 Запуск Boost тестов..."
	./runBoostTests
	@echo "\n⏱️  Запуск бенчмарков..."
	@./runBoostTests --run_test='*/BENCHMARK*' --log_level=message || true

boost_coverage:
	@echo "🧪 Компиляция и запуск Boost тестов с покрытием (g++ / gcov+lcov)..."
	@echo "Сборка: $(CXX) $(CXXFLAGS) $(GCC_COVERAGE_FLAGS) $(BOOST_INCLUDE) $(SRC) $(BOOST_TESTS) -o runBoostTests $(BOOST_LIB)"
	# Удалим старые .gcda чтобы избежать несовместимости
	find . -name '*.gcda' -delete || true
	$(CXX) $(CXXFLAGS) $(GCC_COVERAGE_FLAGS) $(BOOST_INCLUDE) $(SRC) $(BOOST_TESTS) -o runBoostTests $(BOOST_LIB)
	@echo "🚀 Запуск тестов (заполнит профили)..."
	./runBoostTests || true
	@echo "📝 Сбор данных gcov/lcov..."
	# Собираем покрытие
	# Собираем coverage, игнорируем ошибки gcov/inconsistent
	lcov --capture --directory . --output-file coverage.info --ignore-errors gcov,inconsistent || true
	# Исключаем системные файлы
	lcov --remove coverage.info '/usr/*' -o coverage.filtered.info || true
	# Генерируем html (игнорируем отсутствующие)
	genhtml coverage.filtered.info --output-directory coverage_boost_report --ignore-errors missing || true
	@echo "✅ Boost coverage (gcov/lcov) готов. Открыть: $(OPEN_CMD) coverage_boost_report/index.html"

# --------------------
# Очистка
# --------------------
clean:
	rm -f runGTests runBoostTests runCatchTests \
	      coverage.profraw coverage.profdata \
	      coverage_boost.profraw coverage_boost.profdata \
	      coverage_catch.profraw coverage_catch.profdata
	rm -rf coverage_report coverage_boost_report coverage_catch_report
	rm -f lint.log