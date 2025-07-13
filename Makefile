CC=gcc
CFLAGS=-Wall -Wextra -std=c99 -IHeaders -I/mingw64/include
LDFLAGS=-L/mingw64/lib -lsndfile

SRC=src/filter_program.c src/utils.c \
    filters/median.c filters/moving_average.c \
    filters/low_pass.c filters/high_pass.c filters/band_pass.c \
    filters/lms_filter.c filters/fft_spectrum.c

TARGET=filter_program

all:
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.exe *.o src/*.o filters/*.o
