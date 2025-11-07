# Makefile pour Mandelbrot TP

CFLAGS=-O3 -g
LDFLAGS=
TARGET=test mandel

# Cible par défaut
all: $(TARGET)

# Création de la bibliothèque partagée libppm.so à partir de ppm.c
libppm.so: ppm.c
	$(CC) $(CFLAGS) -fPIC -shared $< -o $@

# Compilation de l'exécutable de test
test: main.c libppm.so
	$(CC) $(CFLAGS) $< -L. -lppm -Wl,-rpath=. -o $@

# Compilation de l'exécutable Mandelbrot
mandel: mandel.c libppm.so
	$(CC) $(CFLAGS) $< -L. -lppm -lm -Wl,-rpath=. -o $@

# Nettoyage des fichiers générés
clean:
	rm -fr $(TARGET) *.so *.ppm



