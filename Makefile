.RECIPEPREFIX := >

CXX = clang++
LD = lld
STRIP = llvm-strip

TARGET = Simple_ContactBook

SOURCE = ContactBook.cpp \
         src/Database.cpp \
         src/Input.cpp \
         src/DatabasePath.cpp

OBJECTS = $(SOURCE:.cpp=.o)
DEP = $(OBJECTS:.o=.d)

LIBS = -lsqlite3 -lpcre2-8

OPT_FLAGS = -O3 -march=native -mtune=native
ALIGN_FLAGS = -falign-functions=32 -falign-loops=32
MATH_FLAGS = -fno-math-errno -fno-trapping-math
SECURITY_FLAGS = -fno-semantic-interposition -fomit-frame-pointer -fno-plt
STDLIB_FLAGS = -fstrict-aliasing -fno-rtti -fno-exceptions
LINKER_OPT = -fmerge-all-constants -ffunction-sections -fdata-sections -fvisibility=hidden -fstrict-vtable-pointers
DEBUG_STRIP = -fno-asynchronous-unwind-tables

CXXFLAGS = $(OPT_FLAGS) $(ALIGN_FLAGS) $(MATH_FLAGS) $(SECURITY_FLAGS) \
           -pipe -flto -Wall -Wno-unused -std=c++23 -Iinclude $(STDLIB_FLAGS) \
           $(LINKER_OPT) $(DEBUG_STRIP) -MMD -MP

LDFLAGS = -fuse-ld=$(LD) \
          -Wl,--icf=safe \
          -Wl,--gc-sections \
          -Wl,-O3 \
          -flto \
          -fno-plt

.PHONY: all clean run list add rebuild

all: $(TARGET)

$(TARGET): $(OBJECTS)
>$(CXX) $(OBJECTS) -o $@ $(LDFLAGS) $(LIBS)
>$(STRIP) --strip-all $@
>rm -f $(OBJECTS) $(DEP)

%.o: %.cpp
>$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEP)

clean:
>rm -f $(OBJECTS) $(DEP) $(TARGET)

rebuild: clean all

run: $(TARGET)
>./$(TARGET)

list: $(TARGET)
>./$(TARGET) list

add: $(TARGET)
>./$(TARGET) add
