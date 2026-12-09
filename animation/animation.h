#ifndef ANIMATION_H
#define ANIMATION_H
#include <stdint.h>

typedef struct{
    uint8_t frame[8][4];
    uint16_t durationms;
} animationFrame;

typedef struct{
    const animationFrame *frames;
    uint16_t frame_count;
} animation;

void set_animation(const animation *anim, uint8_t looping);
void update_animation(void);
void start_animation(void);
void stop_animation(void);
void pause_animation(void);
void resume_animation(void);

#endif