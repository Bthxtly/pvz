#ifndef INCLUDE_GUI_TIMER_HPP
#define INCLUDE_GUI_TIMER_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_timer.h>

// Screen dimension constants
const int SCREEN_FPS = 60;
const int SCREEN_TICKS_PER_FRAME = 1000 / SCREEN_FPS;

// The application time based timer
class LTimer {
public:
  // Initializes variables
  LTimer();

  // The various clock actions
  void start();
  void stop();
  void pause();
  void unpause();

  // Gets the timer's time
  Uint32 getTicks();

  // Checks the status of the timer
  bool isStarted();
  bool isPaused();

private:
  // The clock time when the timer started
  Uint32 mStartTicks;

  // The ticks stored when the timer was paused
  Uint32 mPausedTicks;

  // The timer status
  bool mPaused;
  bool mStarted;
};

#endif // INCLUDE_GUI_TIMER_HPP
