CPP = g++
CPPFLAGS = -std=c++17 -Wall -Wextra -pthread -I./include

LIBNAME = liblog.so
APPNAME = logger_app

LIBSRC = src/logger.cpp
APPSRC = app/main.cpp

all: $(LIBNAME) $(APPNAME)

$(LIBNAME): $(LIBSRC)
	$(CPP) $(CPPFLAGS) -fPIC -shared $(LIBSRC) -o $(LIBNAME)

$(APPNAME): $(APPSRC) $(LIBNAME)
	$(CPP) $(CPPFLAGS) $(APPSRC) -L. -lloger -Wl,-rpath,. -o $(APPNAME)

clean:
	rm -f *.o *.so $(APPNAME) *.log

.PHONY: all clean