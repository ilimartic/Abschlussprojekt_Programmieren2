SHELL = cmd.exe
.SHELLFLAGS = /C

CC = g++ # compiler to use
TARGET = build/topology_optimization.exe # default name of the exe
CFLAGS = -Wall -Werror -Wno-error=sign-compare -Wno-error=narrowing -std=c++17 -O2 # default compiler flags

SOURCES = $(wildcard src/*.cpp)  # all *.c files are compiled
OBJECTS = $(patsubst src/%.cpp,build/%.o,$(SOURCES)) # *.o files have same name but moved in build-folder
DEPS = $(OBJECTS:.o=.d)

# Librarypaths
EIGEN = thirdparty/eigen-5.0.1
MCIGRAPH = thirdparty/MCIGraph_lib
# benötigt für MCIGraph:
RAYLIB = $(MCIGRAPH)/thirdparty/raylib-5.0/src
CFLAGS += -I$(MCIGRAPH) -I$(RAYLIB) -I$(EIGEN)
LDFLAGS = -L$(RAYLIB)
LDLIBS = -lraylib -lgdi32 -lwinmm -lopengl32 -lpthread


# To build TARGET we need all OBJECTS i.e. *.o-files
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# Compile source files and generate header dependencies
build/%.o: src/%.cpp | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@


# wegen gitignore:
build:
	if not exist build mkdir build
# adds commands "all" and "run"
.PHONY: all run
# all builds everything
all: $(TARGET)

# run runs the final executable
run: $(TARGET)
	.\$(subst /,\,$(TARGET))


# Include generated header dependencies
-include $(DEPS)