CC = gcc
CFLAGS = -Wall -std=c99 -O3
LDFLAGS = -lm
TARGET = healkristin

SRCS = healkristin.c Files.c City.c Cluster.c Connect.c Prim.c Ciclo.c tasks.c Quests.c
HDRS = Files.h City.h Cluster.h Connect.h Prim.h Ciclo.h tasks.h Quests.h
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)