#include <stdio.h>
#include <complex.h>
#include <math.h>
#include "ppm.h"
#include <string.h>
#include <stdlib.h>
#define TRSH 2.0
#define ITER 1024ull

#define SIZEX 500
#define SIZEY 500

#define ZOOM_STEPS 10
#define ZOOM_FACTOR 0.5

double cx(int x, double min, double max) {
    return min + (max - min) * x / SIZEX;
}

double cy(int y, double min, double max) {
    return min + (max - min) * y / SIZEY;
}

int main() {
    struct ppm_image im;

    double xmin = -2.0, xmax = 1.0;
    double ymin = -1.0, ymax = 1.0;

    char filenames[ZOOM_STEPS][64];

    for (int step = 0; step < ZOOM_STEPS; ++step) {
        ppm_image_init(&im, SIZEX, SIZEY);

        for (int i = 0; i < SIZEX; ++i) {
            for (int j = 0; j < SIZEY; ++j) {
                unsigned long iter = 0;
                double complex c = cx(i, xmin, xmax) + cy(j, ymin, ymax) * I;
                double complex z = 0;

                while (iter < ITER) {
                    if (cabs(z) > TRSH) break;
                    z = z*z + c;
                    iter++;
                }

                int r = (iter * 5) % 256;
                int g = (iter * 15) % 256;
                int b = (iter * 25) % 256;

                ppm_image_setpixel(&im, i, j, r, g, b);
            }
        }

        sprintf(filenames[step], "m_zoom_%02d.ppm", step);
        ppm_image_dump(&im, filenames[step]);
        ppm_image_release(&im);

        printf("Image générée : %s\n", filenames[step]);

        double xmid = (xmin + xmax)/2;
        double ymid = (ymin + ymax)/2;
        double xhalf = (xmax - xmin) * ZOOM_FACTOR / 2;
        double yhalf = (ymax - ymin) * ZOOM_FACTOR / 2;
        xmin = xmid - xhalf;
        xmax = xmid + xhalf;
        ymin = ymid - yhalf;
        ymax = ymid + yhalf;
    }

    // Création du GIF avec ImageMagick
    char cmd[1024] = "convert -delay 20 ";
    for (int step = 0; step < ZOOM_STEPS; ++step) {
        char temp[64];
        sprintf(temp, "m_zoom_%02d.ppm ", step);
        strcat(cmd, temp);
    }
    strcat(cmd, "mandelbrot_zoom.gif");
    int ret = system(cmd);
	if (ret != 0) {
    	fprintf(stderr, "Erreur lors de l'exécution de la commande : %d\n", ret);
	}

    printf("GIF généré : mandelbrot_zoom.gif\n");
    return 0;
}

