// SPDX-License-Identifier: GPL-3.0-only
/* I2S audio output (i2s_out.c). */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "pcm.h"

/* anchor margin: burst time to its push (decode latency), the measured 99.9th percentile + 0.5 ms
 * (docs/CODE.md) */
#define LAT_US 6000
#define HQ_US 9040 /* hq (pcm_hq): the output two frames later, so layers 2 and 3 can refine it */
#define HQ_DELAY (pcm_hq ? HQ_US : 0)

int i2s_init(void);                 /* create the channel and ring (boot); 0 or esp_err_t */
bool i2s_command(const char *line); /* "i2s ..." console commands; false: not one */
void i2s_push(uint64_t t_us,
              const pcm_out_t *f); /* one decoded burst (t_us: its first symbol sample) */
void i2s_hq(bool on);              /* hq on or off (pcm_hq); re-anchors the timeline */
/* hq: the layers the frame two before burst t_us awaits from it: bit 0 layer 2, bit 1 layer 3 (its
 * shift s >= 7); *at (if not NULL): until when they can still be added, that frame's hand-off to
 * the DMA less a guard (us) */
unsigned i2s_hq_want(uint64_t t_us, int64_t *at);
void i2s_refine(uint64_t t_us,
                const pcm_out_t *f); /* hq: burst t_us's layers 2 and 3, fetched after its push */
bool i2s_whole(uint64_t t_us);       /* the gate cuts burst t_us whole: i2s_hq_want or i2s_lost */
bool i2s_lost(uint64_t t_us); /* the frame before burst t_us is a loss its padding copy restores */
void i2s_pad(uint64_t t_us,
             const pcm_out_t *f); /* burst t_us's padding copy (f->pad) into that lost frame */
unsigned i2s_need(void);     /* channels the source plays (pcm_decode's need): bit 0 L0, 1 L1 */
uint32_t i2s_audio_us(void); /* when the last frame with audio went into the ring (us) */
extern int i2s_gain_db;      /* output gain, dB, -40..12 (i2s gain; 0: unity) */
extern bool i2s_vol_follow;  /* follow the bar's volume messages (i2s follow on|off) */
extern bool i2s_sub_follow;  /* and its Woofer level, sub feed (i2s follow sub on|off) */
extern int i2s_vol_v;        /* the last volume value, quarter dB (-80 to 0) */
extern int i2s_sub_q;        /* the last Woofer level, quarter dB (-48 to 24) */
extern volatile bool i2s_vol_dirty;  /* i2s_vol_v or i2s_sub_q not yet written to NVS */
void i2s_vol_set(int v);             /* a volume value (quarter dB, held to -80..0) */
void i2s_sub_set(int q);             /* a Woofer level (quarter dB, held to -48..24) */
void i2s_follow_feed(unsigned type); /* the message type the feed follows: 0x0a, 0x0b, 0 none */
void i2s_header(uint8_t hdr[2][9]);  /* a verified burst header: the volume messages */
extern int i2s_hpf_hz;               /* subsonic filter corner, Hz (0 off; i2s hpf) */
extern int i2s_peq_hz, i2s_peq_db, i2s_peq_q10; /* room EQ: Hz, dB (0 off), Q x 10 */
