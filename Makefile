CC     = cc
CFLAGS = -std=c11 -Wall -Wextra

PARSER = parser
INC    = -I$(PARSER)/include -I$(PARSER)/lexer/include
LIB    = $(PARSER)/build/libparser.a

demo: app.c $(LIB)
	$(CC) $(CFLAGS) $(INC) app.c $(LIB) -o $@

$(LIB):
	$(MAKE) -C $(PARSER) lib

run: demo
	./demo $(FILE)

clean:
	rm -f demo

.PHONY: run clean
