.RECIPEPREFIX := >

CXX = clang++
LD = lld
STRIP = llvm-strip

TARGET = Simple_ContactBook

SOURCE = ContactBook.cpp \
         src/Database.cpp \
         src/Input.cpp \
         src/DatabasePath.cpp

# Native Linux objects
OBJECTS = $(SOURCE:.cpp=.o)
DEP = $(OBJECTS:.o=.d)

# Generic Linux objects
GENERIC_OBJECTS = $(SOURCE:.cpp=.generic.o)
GENERIC_DEP = $(GENERIC_OBJECTS:.o=.d)

# Windows objects
WINDOWS_OBJECTS = $(SOURCE:.cpp=.windows.o)
WINDOWS_DEP = $(WINDOWS_OBJECTS:.o=.d)

LIBS = -lsqlite3 -lpcre2-8

# Native Linux flags
OPT_FLAGS = -O3 -march=native -mtune=native
ALIGN_FLAGS = -falign-functions=32 -falign-loops=32
MATH_FLAGS = -fno-math-errno -fno-trapping-math
SECURITY_FLAGS = -fno-semantic-interposition -fomit-frame-pointer -fno-plt
STDLIB_FLAGS = -fstrict-aliasing -fno-rtti -fno-exceptions
LINKER_OPT = -fmerge-all-constants -ffunction-sections -fdata-sections -fvisibility=hidden -fstrict-vtable-pointers
DEBUG_STRIP = -fno-asynchronous-unwind-tables

CXXFLAGS = $(OPT_FLAGS) $(ALIGN_FLAGS) $(MATH_FLAGS) $(SECURITY_FLAGS) \
           -pipe -flto -Wall -Wno-unused -std=c++23 -Iinclude -Ivendor/sqlite3pp $(STDLIB_FLAGS) \
           $(LINKER_OPT) $(DEBUG_STRIP) -MMD -MP

LDFLAGS = -fuse-ld=$(LD) \
          -Wl,--icf=safe \
          -Wl,--gc-sections \
          -Wl,-O3 \
          -flto \
          -fno-plt

# Generic Linux x86-64
GENERIC_CXX = $(CXX)
GENERIC_STRIP = $(STRIP)

GENERIC_OPT_FLAGS = -O3 -march=x86-64 -mtune=generic

GENERIC_CXXFLAGS = $(filter-out $(OPT_FLAGS) -fno-plt -fno-semantic-interposition -fno-exceptions,$(CXXFLAGS)) \
                   $(GENERIC_OPT_FLAGS)

GENERIC_LDFLAGS = $(LDFLAGS)


# Windows x86-64 (MinGW-w64)
WINDOWS_TARGET = x86_64-w64-mingw32
WINDOWS_SYSROOT = /usr/$(WINDOWS_TARGET)

WINDOWS_CXX = $(CXX) \
              --target=$(WINDOWS_TARGET) \
              -stdlib=libstdc++

WINDOWS_STRIP = $(STRIP)

WINDOWS_OPT_FLAGS = -O3 -march=x86-64 -mtune=generic

WINDOWS_CXXFLAGS = $(filter-out $(OPT_FLAGS) -fno-plt -fno-semantic-interposition -fno-exceptions,$(CXXFLAGS)) \
                   $(WINDOWS_OPT_FLAGS) \
                   -std=c++23 \
                   -fexceptions \
                   -DWIN32_LEAN_AND_MEAN \
                   -DNOMINMAX \
                   -I$(WINDOWS_SYSROOT)/include \
                   -Iinclude \
                   -Ivendor/sqlite3pp \
                   -Ivendor \
                   -include windows.h

WINDOWS_LDFLAGS = -fuse-ld=lld \
                  --target=$(WINDOWS_TARGET) \
                  -stdlib=libstdc++ \
                  -Wl,--gc-sections \
                  -flto

WINDOWS_LIBS = -L$(WINDOWS_SYSROOT)/lib -lsqlite3 -lpcre2-8 -lstdc++exp

.PHONY: all clean run list add rebuild generic windows

# Default: native Linux
all: $(TARGET)

$(TARGET): $(OBJECTS)
>$(CXX) $(OBJECTS) -o $@ $(LDFLAGS) $(LIBS)
>$(STRIP) --strip-all $@
>rm -f $(OBJECTS) $(DEP)

%.o: %.cpp
>$(CXX) $(CXXFLAGS) -c $< -o $@

# Generic Linux x86-64
generic: $(GENERIC_OBJECTS)
>$(GENERIC_CXX) $(GENERIC_OBJECTS) -o $(TARGET)_generic $(GENERIC_LDFLAGS) $(LIBS)
>$(GENERIC_STRIP) --strip-all $(TARGET)_generic
>rm -f $(GENERIC_OBJECTS) $(GENERIC_DEP)

%.generic.o: %.cpp
>$(GENERIC_CXX) $(GENERIC_CXXFLAGS) -MF $(@:.o=.d) -c $< -o $@

# Windows x86-64
windows: $(WINDOWS_OBJECTS)
>$(WINDOWS_CXX) $(WINDOWS_OBJECTS) -o $(TARGET).exe $(WINDOWS_LDFLAGS) $(WINDOWS_LIBS)
>$(WINDOWS_STRIP) --strip-all $(TARGET).exe
>rm -f $(WINDOWS_OBJECTS) $(WINDOWS_DEP)

%.windows.o: %.cpp
>$(WINDOWS_CXX) $(WINDOWS_CXXFLAGS) -MF $(@:.o=.d) -c $< -o $@

# Dependency files
-include $(DEP) $(GENERIC_DEP) $(WINDOWS_DEP)

clean:
>rm -f $(OBJECTS) $(DEP) \
>      $(GENERIC_OBJECTS) $(GENERIC_DEP) \
>      $(WINDOWS_OBJECTS) $(WINDOWS_DEP) \
>      $(TARGET) $(TARGET)_generic $(TARGET).exe

rebuild: clean all

run: $(TARGET)
>./$(TARGET)

list: $(TARGET)
>./$(TARGET) list

add: $(TARGET)
>./$(TARGET) add