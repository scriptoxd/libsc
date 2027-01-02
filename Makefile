CC      ?= gcc
AR      ?= ar
PKG_CFG ?= pkg-config

# Installation paths
PREFIX      ?= /usr/local
LIBDIR      ?= $(PREFIX)/lib
INCLUDEDIR  ?= $(PREFIX)/include
PKGCONFDIR  ?= $(LIBDIR)/pkgconfig

# Versioning
LIB_NAME := libsc
VER_MAJ  := 1
VER_MIN  := 0
VER_PAT  := 0
VERSION  := $(VER_MAJ).$(VER_MIN).$(VER_PAT)
REALNAME := $(LIB_NAME).so.$(VERSION)
SONAME   := $(LIB_NAME).so.$(VER_MAJ)
LINKERNAME := $(LIB_NAME).so

# Project files
SO_FILE  := build/lib/$(REALNAME)
A_FILE   := build/lib/$(LIB_NAME).a
MAP_FILE := $(LIB_NAME).map
PC_FILE  := $(LIB_NAME).pc

SRCS := $(wildcard src/*.c)
OBJS := $(patsubst src/%.c,build/lib/%.o,$(SRCS))
HDRS := $(addprefix include/,sugar_main.h sugar_types.h)

# External dependencies
DEPS := libcdio ncursesw libpulse libpulse-simple

PKG_CFLAGS := $(shell $(PKG_CFG) --cflags $(DEPS))
PKG_LIBS   := $(shell $(PKG_CFG) --libs $(DEPS))

# Compiler / linker flags
CFLAGS  ?= -fPIC -O2 -march=native -mtune=native -Wall -Wextra -Iinclude -pthread
LDFLAGS := -shared -Wl,--version-script=$(MAP_FILE) -Wl,-soname,$(SONAME)

.PHONY: all clean install uninstall symbols

all: $(SO_FILE) $(A_FILE)

# Compile object files from src/sugar_*.c -> build/lib/sugar_*.o
build/lib/%.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c -o $@ $<

# Shared library (.so)
$(SO_FILE): $(OBJS) $(MAP_FILE)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) -o $@ $(OBJS) $(PKG_LIBS)
	ln -sf $(REALNAME) build/lib/$(SONAME)
	ln -sf $(SONAME) build/lib/$(LINKERNAME)

# Static library (.a)
$(A_FILE): $(OBJS)
	@mkdir -p $(@D)
	$(AR) rcs $@ $^

# Install library, headers, and pkg-config file
install: all
	install -d $(DESTDIR)$(LIBDIR)
	install -d $(DESTDIR)$(INCLUDEDIR)/sc
	install -d $(DESTDIR)$(PKGCONFDIR)
	install -m 755 $(SO_FILE) $(DESTDIR)$(LIBDIR)/
	ln -sf $(REALNAME) $(DESTDIR)$(LIBDIR)/$(SONAME)
	ln -sf $(SONAME) $(DESTDIR)$(LIBDIR)/$(LINKERNAME)
	install -m 644 $(A_FILE) $(DESTDIR)$(LIBDIR)/
	install -m 644 $(HDRS) $(DESTDIR)$(INCLUDEDIR)/sc/
	install -m 644 $(PC_FILE) $(DESTDIR)$(PKGCONFDIR)/
	-ldconfig

uninstall:
	rm -f $(DESTDIR)$(LIBDIR)/$(REALNAME)
	rm -f $(DESTDIR)$(LIBDIR)/$(SONAME)
	rm -f $(DESTDIR)$(LIBDIR)/$(LINKERNAME)
	rm -f $(DESTDIR)$(LIBDIR)/$(LIB_NAME).a
	rm -rf $(DESTDIR)$(INCLUDEDIR)/sc
	rm -f $(DESTDIR)$(PKGCONFDIR)/$(PC_FILE)
	-ldconfig

clean:
	rm -rf build

symbols: $(SO_FILE)
	nm -D --defined-only $(SO_FILE) | grep " T "
