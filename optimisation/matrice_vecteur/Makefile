# Variables
CC = gcc
CFLAGS = -Wall -O0 -mavx2 -mavx512f -mavx512dq
SOURCES = $(wildcard *.c)
OBJECTS = $(SOURCES:.c=.o)
HEADERS = $(wildcard *.h)
TARGET = main
SIZES = 1 2 4 8 16 32 64 128 184 256 

all: $(TARGET)

# Lien de l'exécutable
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ 

# Compilation des fichiers objets
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Test pour lancer plusieurs fois à la suite le programme en séquentiel
bench:
	@> data_1D.txt
	@> data_2D.txt
	@< dataStat.txt
	@for n in $(SIZES); do \
		gcc -O0 -DN=$$n main.c calcul.c mesure.c aleatoire.c affichage.c courbe.c -o prog && \
		./prog; \
	done

# Test pour lancer plusieurs fois à la suite le programme en AVX2
avx:
	@> dataAVX.txt
	@> dataAVX512.txt
	@for n in $(SIZES); do \
		$(CC) $(CFLAGS) -DN=$$n $(SOURCES) -o prog && \
		./prog; \
	done

# Nettoyage
clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean