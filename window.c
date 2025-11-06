
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define window names
#define WINDOW_NAME_MAIN "Main Window"
#define WINDOW_NAME_LEFT "Left Window"
#define WINDOW_NAME_RIGHT "Right Window"


int main() {
  Display *display;
  Window mainWin, leftWin, rightWin;
  int screen;
  GC gc;
  XEvent event;


  // Open a connection to the X server
  display = XOpenDisplay(NULL);
  if (display == NULL) {
    fprintf(stderr, "Cannot open display\n");
    exit(1);
  }

  screen = DefaultScreen(display);

  // Get screen dimensions
  int screenWidth = XDisplayWidth(display, screen);
  int screenHeight = XDisplayHeight(display, screen);

  // Create the main window
  mainWin = XCreateSimpleWindow(display, RootWindow(display, screen), 0, 0,
                                screenWidth / 2, screenHeight, 0,
                                BlackPixel(display, screen), WhitePixel(display, screen));

  // XStoreWindow(display, mainWin, RootWindow(display, screen));
  XMapWindow(display, mainWin);


  // Create the left window
  leftWin = XCreateSimpleWindow(display, RootWindow(display, screen),
                                screenWidth / 2, 0,
                                screenWidth / 4, screenHeight, 0,
                                BlackPixel(display, screen), WhitePixel(display, screen));
  // XStoreWindow(display, leftWin, RootWindow(display, screen));
  XMapWindow(display, leftWin);

  // Create the right window
  rightWin = XCreateSimpleWindow(display, RootWindow(display, screen),
                                screenWidth / 2, 0,
                                screenWidth / 4, screenHeight, 0,
                                BlackPixel(display, screen), WhitePixel(display, screen));
  // XStoreWindow(display, rightWin, RootWindow(display, screen));
  XMapWindow(display, rightWin);


  // Create a graphics context (GC) for drawing
  gc = XCreateGC(display, 0, 0, 0); //  Black

  // Event loop
  while (1) {
    XNextEvent(display, &event);

    switch (event.type) {
      case Expose: {
        // Clear the windows
        XClearWindow(display, mainWin);
        XClearWindow(display, leftWin);
        XClearWindow(display, rightWin);


        // Draw some text in the windows (example)
        XDrawString(display, mainWin, gc, 10, 10,"Main Window",    sizeof("Main Window"));
        XDrawString(display, leftWin, gc, 10, 10,"Left Window",    sizeof("Left Window"));
        XDrawString(display, rightWin, gc,10, 10, "Right Window", sizeof( "Right Window"));
        break;
      }

      default:
        // Handle other events (e.g., keypresses, mouse clicks) -  Optional.
        // You can add code here to respond to other events
        break;
    }
  }

  // Cleanup
  XFreeGC(display, gc);
  XDestroyWindow(display, mainWin);
  XDestroyWindow(display, leftWin);
  XDestroyWindow(display, rightWin);
  XCloseDisplay(display);

  return 0;
}
