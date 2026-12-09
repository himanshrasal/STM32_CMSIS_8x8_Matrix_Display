#include "animation.h"
#include "timer.h"
#include "matrix.h"

static const animation *current_animation = 0;

static uint8_t playback = 0;
static uint8_t is_looping = 0;
static uint8_t playback_ended = 0;
static uint16_t current_frame = 0;
static uint32_t frame_start_time = 0;
// uint32_t frame_time = 0;

void set_animation(const animation *anim, uint8_t looping)
{
    if (anim == 0 || anim->frame_count == 0 || anim->frames == 0)
        return;

    current_animation = anim;
    playback = 0;
    is_looping = looping;
    current_frame = 0;
    frame_start_time = 0;
    playback_ended = 0;
};

void update_animation()
{
    if (!playback || current_animation == 0)
        return;

    if (playback_ended && !is_looping)
        return;

    if ((uint32_t)(system_ms - frame_start_time) >= current_animation->frames[current_frame].durationms)
    {
        frame_start_time += current_animation->frames[current_frame].durationms;

        if (current_frame + 1 >= current_animation->frame_count)
        {
            if (is_looping)
                current_frame = 0;
            else
            {
                playback_ended = 1;
                playback = 0;
                return;
            }
        }
        else
        {
            current_frame++;
        }

        framebuffer_draw((current_animation->frames[current_frame]).frame);
    }
};

void start_animation(void)
{
    if (current_animation == 0)
        return;

    frame_start_time = system_ms;
    current_frame = 0;
    playback_ended = 0;
    playback = 1;

    framebuffer_draw(current_animation->frames[0].frame);
}

void stop_animation(void){
    current_frame = 0;
    playback_ended = 1;
    playback = 0;

    framebuffer_clear();
}

void resume_animation(void)
{
    if (current_animation == 0 || playback_ended)
        return;

    frame_start_time = system_ms;
    playback = 1;
}

void pause_animation()
{
    playback = 0;
};