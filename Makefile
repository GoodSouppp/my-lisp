CC      = gcc
CFLAGS  = -Wall -Wextra -g -Isources
TARGET  = my-lisp
SRC_DIR = sources

SRCS    = $(SRC_DIR)/parser.tab.c $(SRC_DIR)/lexer.c $(SRC_DIR)/types.c \
          $(SRC_DIR)/tab_symbols.c $(SRC_DIR)/calculs.c $(SRC_DIR)/affichage.c
OBJS    = $(SRCS:.c=.o)
HEADERS = $(SRC_DIR)/types.h $(SRC_DIR)/tab_symbols.h $(SRC_DIR)/calculs.h $(SRC_DIR)/affichage.h

all: $(TARGET)

$(SRC_DIR)/parser.tab.c $(SRC_DIR)/parser.tab.h: $(SRC_DIR)/parser.y
	bison -d -o $(SRC_DIR)/parser.tab.c $(SRC_DIR)/parser.y

$(SRC_DIR)/lexer.c: $(SRC_DIR)/lexer.l $(SRC_DIR)/parser.tab.h
	flex -o $(SRC_DIR)/lexer.c $(SRC_DIR)/lexer.l

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): $(HEADERS)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ -lm

clean:
	rm -f $(SRC_DIR)/*.o $(SRC_DIR)/parser.tab.c $(SRC_DIR)/parser.tab.h $(SRC_DIR)/lexer.c $(TARGET)