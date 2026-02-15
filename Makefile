TARGET   ?= linux
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror -Iinclude

LDFLAGS  :=

ifeq ($(TARGET),windows)
  CXX      := x86_64-w64-mingw32-g++
  AR       := x86_64-w64-mingw32-ar
  BUILDDIR := build/windows
  CLI_BIN  := $(BUILDDIR)/gpak-extract.exe
  LDFLAGS  += -static
else
  CXX      ?= g++
  AR       ?= ar
  BUILDDIR := build/linux
  CLI_BIN  := $(BUILDDIR)/gpak-extract
endif

LIB      := $(BUILDDIR)/libgpak.a
LIB_OBJ  := $(BUILDDIR)/gpak.o
CLI_OBJ  := $(BUILDDIR)/main.o

.PHONY: all clean

all: $(LIB) $(CLI_BIN)

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

$(LIB_OBJ): src/gpak.cpp include/gpak/gpak.hpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(LIB): $(LIB_OBJ)
	$(AR) rcs $@ $<

$(CLI_OBJ): src/main.cpp include/gpak/gpak.hpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(CLI_BIN): $(CLI_OBJ) $(LIB)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $^ -o $@

clean:
	rm -rf build
