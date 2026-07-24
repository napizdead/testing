CPP = g++
CPPFLAGS = -std=c++17 -Wall -Wextra -pthread -I./include

LIBNAME = liblogger.so
APPNAME = logger_app

LIBSRC = src/logger.cpp
APPSRC = app/main.cpp

all: $(LIBNAME) $(APPNAME)

$(LIBNAME): $(LIBSRC)
	$(CPP) $(CPPFLAGS) -fPIC -shared $(LIBSRC) -o $(LIBNAME)

$(APPNAME): $(APPSRC) $(LIBNAME)
	$(CPP) $(CPPFLAGS) $(APPSRC) -L. -llogger -Wl,-rpath,. -o $(APPNAME)

test: $(APPNAME)
	@echo " >>> Запуск автоматизированного теста..."
	@printf "Первое тестовое сообщение без уровня\nmid Тестовое предупреждение\nhigh Критическая тестовая ошибка\nexit\n" | ./$(APPNAME) test_log.txt low
	@echo: " >>>> Тестирование завершено. Содержимое журнала:"
	@cat test_log.txt

clean:
	rm -f *.o *.so $(APPNAME) *.log

.PHONY: all clean test