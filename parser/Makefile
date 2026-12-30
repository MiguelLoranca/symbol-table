CC       = cc
WARN     = -Wall -Wextra -Wpedantic
CFLAGS   = -std=c11 $(WARN) -O2
CPPFLAGS = -Iinclude -Isrc -I$(LEXER)/include -MMD -MP
LDFLAGS  =

# make clean && make DEBUG=1 run
# DEBUG=1 builds with AddressSanitizer, UBSan and debug info
ifeq ($(DEBUG),1)
    CFLAGS  = -std=c11 $(WARN) -g -fsanitize=address,undefined -fno-omit-frame-pointer
    LDFLAGS = -fsanitize=address,undefined
endif

LEXER    = lexer
BUILD    = build
OBJDIR   = $(BUILD)/obj
TARGET   = $(BUILD)/parser
LEXERLIB = $(LEXER)/build/liblexer.a

SRCS = app.c $(wildcard src/*/*.c)
OBJS = $(SRCS:%.c=$(OBJDIR)/%.o)

# tests link every object except app.o, which has its own main()
TEST_SRCS = tests/test_parser.c
TEST_OBJS = $(TEST_SRCS:%.c=$(OBJDIR)/%.o) $(filter-out $(OBJDIR)/app.o,$(OBJS))
TEST_BIN  = $(BUILD)/tests/test_parser

# static library: parser objects (not app.o) plus the lexer's objects
LIB        = $(BUILD)/libparser.a
LIB_OBJS   = $(filter-out $(OBJDIR)/app.o,$(OBJS))
LEXER_SRCS = $(wildcard $(LEXER)/src/*/*.c)
LEXER_OBJS = $(LEXER_SRCS:$(LEXER)/src/%.c=$(LEXER)/build/%.o)

# install location, override with: make install PREFIX=/some/dir
PREFIX    ?= /usr/local
LIBDIR     = $(PREFIX)/lib
INCDIR     = $(PREFIX)/include
HEADERS    = $(wildcard include/*/*.h) $(wildcard $(LEXER)/include/*/*.h)
INSTALLED  = $(foreach h,$(HEADERS),$(INCDIR)/$(lastword $(subst include/, ,$(h))))

DEPS = $(OBJS:.o=.d) $(TEST_SRCS:%.c=$(OBJDIR)/%.d)

all: $(TARGET) $(LIB)

lib: $(LIB)

$(LIB): $(LIB_OBJS) $(LEXERLIB)
	@rm -f $@
	$(AR) rcs $@ $(LIB_OBJS) $(LEXER_OBJS)

install: $(LIB)
	install -d $(LIBDIR) $(INCDIR)/parser $(INCDIR)/utils $(INCDIR)/lexer
	install -m 644 $(LIB) $(LIBDIR)
	install -m 644 include/parser/*.h $(INCDIR)/parser
	install -m 644 include/utils/*.h $(INCDIR)/utils
	install -m 644 $(LEXER)/include/lexer/*.h $(INCDIR)/lexer

# removes only the files that install copied
uninstall:
	rm -f $(LIBDIR)/libparser.a $(INSTALLED)
	-rmdir $(INCDIR)/parser $(INCDIR)/utils $(INCDIR)/lexer 2>/dev/null

$(TARGET): $(OBJS) $(LEXERLIB)
	$(CC) $(LDFLAGS) $(OBJS) $(LEXERLIB) -o $@

$(TEST_BIN): $(TEST_OBJS) $(LEXERLIB)
	@mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $(TEST_OBJS) $(LEXERLIB) -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(LEXERLIB): FORCE
	$(MAKE) -C $(LEXER)

FORCE:

run: $(TARGET)
	./$(TARGET)

# make clean && make DEBUG=1 tests
tests: $(TEST_BIN)
	./$(TEST_BIN)

clean:
	rm -rf $(BUILD)
	$(MAKE) -C $(LEXER) clean

-include $(DEPS)

.PHONY: all lib install uninstall run tests clean FORCE
