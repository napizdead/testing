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

clean:
	rm -f *.o *.so $(APPNAME) *.log

.PHONY: all clean