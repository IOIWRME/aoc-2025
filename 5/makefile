rwildcard=$(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))
src = $(call rwildcard,src,*.c)
obj = $(notdir $(src:%.c=%.o))

EXEC = a.out
PKGS = ""

VERSION = -std=gnu23
CMPFLAGS = -g -O3 -Wall -I inc -I ~/.local/include
PKG_CFLAGS = $(shell pkg-config --silence-errors -cflags $(PKGS) 2> /dev/null)
CFLAGS = $(VERSION) $(CMPFLAGS) $(PKG_CFLAGS)
LIBGCC = $(shell $(CC) $(CFLAGS) -print-libgcc-file-name)

LINKER = $(CC)
LNKFLAGS = -L ~/.local/lib
LIBS = -lm
PKG_LIBS = $(shell pkg-config --silence-errors -libs $(PKGS) 2> /dev/null)
LDFLAGS := $(LNKFLAGS) $(LIBS) $(PKG_LIBS)

$(EXEC): $(obj)
	$(LINKER) -o $(@) $(^) $(LDFLAGS)

$(obj): $(src)
	$(CC) -c $(^) $(CFLAGS)

.PHONY: clean
clean:
	rm -f $(obj) $(EXEC)
