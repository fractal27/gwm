#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
       if (argc < 2) {
              fprintf(stderr, "Usage: %s <image.png>\n", argv[0]);
              return 1;
       }

       int w, h, n;
       unsigned char *data = stbi_load(argv[1], &w, &h, &n, 4);
       if (!data) {
              fprintf(stderr, "Failed to load image: %s\n", argv[1]);
              return 1;
       }

       Display *dpy = XOpenDisplay(NULL);
       if (!dpy) {
              fprintf(stderr, "Cannot open display\n");
              stbi_image_free(data);
              return 1;
       }

       int screen = DefaultScreen(dpy);
       Visual *visual = DefaultVisual(dpy, screen);
       int depth = DefaultDepth(dpy, screen);
       Window root = RootWindow(dpy, screen);

       Window win = XCreateSimpleWindow(
                     dpy, root, 100, 100, w, h, 0,
                     BlackPixel(dpy, screen), WhitePixel(dpy, screen)
                     );

       XSelectInput(dpy, win, ExposureMask | KeyPressMask);
       XMapWindow(dpy, win);
       GC gc = XCreateGC(dpy, win, 0, NULL);

       XEvent e;
       while (1) {
              XNextEvent(dpy, &e);
              if (e.type == Expose) {
                     XImage *img = XCreateImage(dpy, visual, depth, ZPixmap, 0, NULL, w, h, 32, 0);
                     if (!img) {
                            fprintf(stderr, "Failed to create XImage\n");
                            break;
                     }

                     int bytes_per_pixel = img->bits_per_pixel / 8;
                     img->data = malloc(img->bytes_per_line * h);
                     if (!img->data) {
                            fprintf(stderr, "Out of memory for image buffer\n");
                            XDestroyImage(img);
                            break;
                     }

                     for (int y = 0; y < h; y++) {
                            for (int x = 0; x < w; x++) {
                                   int si = (y * w + x) * 4; // source index
                                   unsigned char r = data[si + 0];
                                   unsigned char g = data[si + 1];
                                   unsigned char b = data[si + 2];

                                   unsigned long pixel =
                                          ((r << 16) & 0x00FF0000) |
                                          ((g << 8)  & 0x0000FF00) |
                                          (b & 0x000000FF);

                                   unsigned char *dst = (unsigned char *)img->data + y * img->bytes_per_line + x * bytes_per_pixel;

                                   // Write pixel according to byte order
                                   if (img->byte_order == LSBFirst) {
                                          dst[0] = pixel & 0xFF;
                                          dst[1] = (pixel >> 8) & 0xFF;
                                          dst[2] = (pixel >> 16) & 0xFF;
                                   } else {
                                          dst[0] = (pixel >> 16) & 0xFF;
                                          dst[1] = (pixel >> 8) & 0xFF;
                                          dst[2] = pixel & 0xFF;
                                   }
                            }
                     }

                     XPutImage(dpy, win, gc, img, 0, 0, 0, 0, w, h);
                     XDestroyImage(img);
              } else if (e.type == KeyPress) {
                     break;
              }
       }

       XFreeGC(dpy, gc);
       XDestroyWindow(dpy, win);
       XCloseDisplay(dpy);
       stbi_image_free(data);

       return 0;
}
