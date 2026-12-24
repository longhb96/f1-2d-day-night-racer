#ifndef F1_TYPES_H
#define F1_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/* ============================================================================
 * Shared Module Contract (Locked on Day 1)
 * Used by: f1_input, f1_game, f1_render, f1_audio_sys, and main (FreeRTOS)
 * ============================================================================ */

#define F1_SCREEN_W       240
#define F1_SCREEN_H       320
#define F1_HUD_HEIGHT     24
#define F1_MAX_ENTITIES   4

/* Game states: STATE_LIGHTS_OUT is reserved for Sprint 2 */
typedef enum {
    STATE_MENU = 0,
    STATE_LIGHTS_OUT,   /* Sprint 2: 5 red lights + 1 ms reaction timer */
    STATE_RACING,
    STATE_GAME_OVER,
    STATE_POWER_OFF
} F1_GameState_t;

typedef enum {
    SFX_NONE = 0,
    SFX_ENGINE_TICK,    /* Continuous engine pitch mapped to speed */
    SFX_DRS_ON,
    SFX_CRASH,
    SFX_LIGHT_BEEP,     /* Sprint 2: Lights-Out countdown beep */
    SFX_GAME_OVER
} F1_SoundEvent_t;

typedef enum {
    ENTITY_OPPONENT = 0,
    ENTITY_DRS_PICKUP,  /* Sprint 2 */
    ENTITY_OIL_SLICK    /* Sprint 2 */
} F1_EntityType_t;

/* Produced by InputTask (f1_input.c) -> consumed by GameTask (f1_game.c) */
typedef struct {
    int8_t   steer;           /* -100 (left) .. 0 .. +100 (right), deadzone applied */
    int8_t   throttle;        /* -100 (brake) .. 0 .. +100 (gas) */
    uint16_t ldr_raw;         /* 0..4095 raw 12-bit ADC sample from PA3 */
    bool     is_night;        /* Hysteresis-filtered Day/Night flag */
    bool     btn_drs_pressed; /* Debounced PA0 press, latched until F1_Input_Consume() reads it */
    bool     btn_long_press;  /* PA0 held >= 2 s; only STATE_MENU acts on it (-> Standby) */
} F1_Input_t;

typedef struct {
    int16_t         x;
    int16_t         y;
    uint8_t         lane;
    uint8_t         active;
    F1_EntityType_t type;
} F1_Entity_t;

/* Snapshot sent from GameTask -> RenderAudioTask via osMessageQueue */
typedef struct {
    F1_GameState_t  state;
    int16_t         player_x;       /* Player car center X (px, 0..239) */
    int16_t         road_center_x;  /* Road center X; one value for the whole screen */
    uint16_t        road_offset_y;  /* Scrolling dash/curb phase */
    uint16_t        speed;          /* Simulated km/h (80..340) */
    uint16_t        max_speed;      /* Highest speed this race, for UART telemetry */
    uint32_t        distance_m;     /* Distance traveled (m) */
    uint32_t        score;
    uint32_t        best_score;
    uint8_t         drs_charge;     /* 0..100 % */
    bool            drs_active;
    bool            is_night;
    uint8_t         lives;          /* Remaining lives (starts at 3) */
    uint8_t         lights_count;   /* Sprint 2: 0..5 illuminated red lights */
    uint16_t        reaction_ms;    /* Sprint 2: 1 ms launch reaction time */
    F1_Entity_t     entities[F1_MAX_ENTITIES];
    F1_SoundEvent_t sound_evt;      /* Cleared only after a successful queue put */
} F1_FrameState_t;

#endif /* F1_TYPES_H */
