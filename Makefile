CC = gcc
AS = as
LD = ld

CFLAGS = -c -nostdlib -fno-stack-protector -fno-builtin
LDFLAGS = --entry main -z noexecstack

TARGET = shell
OBJS = shell.o sys.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(LD) -o $(TARGET) $(OBJS) $(LDFLAGS)

shell.o: shell.c
	$(CC) $(CFLAGS) shell.c -o shell.o

sys.o: sys.s
	$(AS) sys.s -o sys.o

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
