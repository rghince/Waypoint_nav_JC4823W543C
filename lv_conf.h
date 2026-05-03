/**
 * @file lv_conf.h
 * Clean LVGL v9 Configuration for Arduino/ESP32-S3
 */

#if 1 /* Set it to "1" to enable content */

#ifndef LV_CONF_H
#define LV_CONF_H

#ifndef __ASSEMBLY__
#include <stdint.h>
#include "esp_heap_caps.h" // Required for PSRAM allocation
#endif

/*====================
   COLOR SETTINGS
 *====================*/
#define LV_COLOR_DEPTH     16
//#define LV_COLOR_CHROMA_KEY lv_color_hex(0x0000FF) // If using a chroma key colour, define it here
//#define LV_COLOR_CHROMA_KEY RGB565_GREEN // If using a chroma key colour, define it here

#define LV_THEME_DEFAULT_DARK 1

/*====================
   MEMORY SETTINGS
 *====================*/

#define LV_USE_STDLIB_MALLOC    LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_STRING    LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_SPRINTF   LV_STDLIB_BUILTIN

#define LV_STDINT_INCLUDE       <stdint.h>
#define LV_STDDEF_INCLUDE       <stddef.h>
#define LV_STDBOOL_INCLUDE      <stdbool.h>
#define LV_INTTYPES_INCLUDE     <inttypes.h>
#define LV_LIMITS_INCLUDE       <limits.h>
#define LV_STDARG_INCLUDE       <stdarg.h>

#if LV_USE_STDLIB_MALLOC == LV_STDLIB_BUILTIN
    /*Size of the memory available for `lv_malloc()` in bytes (>= 2kB)*/
    #define LV_MEM_SIZE (128 * 1024U)          /*[bytes]*/

    /*Size of the memory expand for `lv_malloc()` in bytes*/
    #define LV_MEM_POOL_EXPAND_SIZE 0

    /*Set an address for the memory pool instead of allocating it as a normal array. Can be in external SRAM too.*/
    #define LV_MEM_ADR 0     /*0: unused*/
    /*Instead of an address give a memory allocator that will be called to get a memory pool for LVGL. E.g. my_malloc*/
    #if LV_MEM_ADR == 0
        #undef LV_MEM_POOL_INCLUDE
        #undef LV_MEM_POOL_ALLOC
    #endif
#endif  /*LV_USE_STDLIB_MALLOC == LV_STDLIB_BUILTIN*/


/* The stack size of the drawing thread.
 * NOTE: If FreeType or ThorVG is enabled, it is recommended to set it to 32KB or more.
 */
#define LV_DRAW_THREAD_STACK_SIZE    (8 * 1024)   /*[bytes]*/

#define LV_USE_DRAW_SW 1
#if LV_USE_DRAW_SW == 1

	/*
	 * Selectively disable color format support in order to reduce code size.
	 * NOTE: some features use certain color formats internally, e.g.
	 * - gradients use RGB888
	 * - bitmaps with transparency may use ARGB8888
	 */

	#define LV_DRAW_SW_SUPPORT_RGB565		1
	#define LV_DRAW_SW_SUPPORT_RGB565A8		1
	#define LV_DRAW_SW_SUPPORT_RGB888		1
	#define LV_DRAW_SW_SUPPORT_XRGB8888		1
	#define LV_DRAW_SW_SUPPORT_ARGB8888		1
	#define LV_DRAW_SW_SUPPORT_L8			1
	#define LV_DRAW_SW_SUPPORT_AL88			1
	#define LV_DRAW_SW_SUPPORT_A8			1
	#define LV_DRAW_SW_SUPPORT_I1			1

	/* Set the number of draw unit.
     * > 1 requires an operating system enabled in `LV_USE_OS`
     * > 1 means multiple threads will render the screen in parallel */
    #define LV_DRAW_SW_DRAW_UNIT_CNT    1

    /* Use Arm-2D to accelerate the sw render */
    #define LV_USE_DRAW_ARM2D_SYNC      0

    /* Enable native helium assembly to be compiled */
    #define LV_USE_NATIVE_HELIUM_ASM    0

    /* 0: use a simple renderer capable of drawing only simple rectangles with gradient, images, texts, and straight lines only
     * 1: use a complex renderer capable of drawing rounded corners, shadow, skew lines, and arcs too */
    #define LV_DRAW_SW_COMPLEX          1

    #if LV_DRAW_SW_COMPLEX == 1
        /*Allow buffering some shadow calculation.
        *LV_DRAW_SW_SHADOW_CACHE_SIZE is the max. shadow size to buffer, where shadow size is `shadow_width + radius`
        *Caching has LV_DRAW_SW_SHADOW_CACHE_SIZE^2 RAM cost*/
        #define LV_DRAW_SW_SHADOW_CACHE_SIZE 0

        /* Set number of maximally cached circle data.
        * The circumference of 1/4 circle are saved for anti-aliasing
        * radius * 4 bytes are used per circle (the most often used radiuses are saved)
        * 0: to disable caching */
        #define LV_DRAW_SW_CIRCLE_CACHE_SIZE 4
    #endif

    #define  LV_USE_DRAW_SW_ASM     LV_DRAW_SW_ASM_NONE

    #if LV_USE_DRAW_SW_ASM == LV_DRAW_SW_ASM_CUSTOM
        #define  LV_DRAW_SW_ASM_CUSTOM_INCLUDE ""
    #endif

    /* Enable drawing complex gradients in software: linear at an angle, radial or conical */
    #define LV_USE_DRAW_SW_COMPLEX_GRADIENTS    0
#endif

/*====================
   HAL SETTINGS
 *====================*/
#define LV_DEF_REFR_PERIOD  33      /* [ms] ~30 FPS */
#define LV_DPI_DEF          130     /* Set your screen's DPI */

/*====================
   DRAW SETTINGS
 *====================*/
/* FIX: Disable ASM to avoid 'Unknown Opcode' errors in Arduino */
#define LV_USE_DRAW_SW_ASM_NEON    0
#define LV_USE_DRAW_SW_ASM_HELIUM  0
#define LV_USE_DRAW_SW_ASM_CUSTOM  0

/* Image Cache: Use a large cache if you have PSRAM (e.g., 2MB) */
//#define LV_CACHE_DEF_SIZE       (2 * 1024 * 1024)
#define LV_CACHE_DEF_SIZE     0
#define LV_CACHE_CUSTOM_ALLOC 0 // Set to 0 to use LV_MEM_CUSTOM_ALLOC

/* Use SD card for images */
#define LV_USE_FS_ARDUINO_SD 1
#if LV_USE_FS_ARDUINO_SD
    #define LV_FS_ARDUINO_SD_LETTER 'S'   /* The drive letter will be S:/ */
    #define LV_FS_ARDUINO_SD_CS_PIN 5     /* Set to your SD Card CS pin */
#endif

/* Also enable the PNG decoder if your images are .png */
#define LV_USE_LODEPNG 1
/* Enable binary images */
#define LV_USE_BIN_DECODER 1
//#define LV_USE_TJPGD 1
#define LV_USE_BMP 1
//#define LV_USE_LODEPNG 1
//#define LV_USE_PNG 1


#define LV_USE_FS_POSIX 1
#if LV_USE_FS_POSIX
  #define LV_FS_POSIX_LETTER 'S'     /* Drive letter */
  #define LV_FS_POSIX_PATH ""         /* Leave empty for relative paths */
  #define LV_FS_POSIX_CACHE_SIZE 512  /* Helps performance */
#endif

#define LV_USE_OS LV_OS_FREERTOS

#if LV_USE_OS == LV_OS_CUSTOM
    #define LV_OS_CUSTOM_INCLUDE <stdint.h>
#endif
#if LV_USE_OS == LV_OS_FREERTOS
	/*
	 * Unblocking an RTOS task with a direct notification is 45% faster and uses less RAM
	 * than unblocking a task using an intermediary object such as a binary semaphore.
	 * RTOS task notifications can only be used when there is only one task that can be the recipient of the event.
	 */
	#define LV_USE_FREERTOS_TASK_NOTIFY 1
#endif

/*====================
   FEATURE USAGE
 *====================*/
#define LV_USE_LOG      1
#if LV_USE_LOG
    #define LV_LOG_LEVEL LV_LOG_LEVEL_WARN
#endif
#define LV_LOG_PRINTF 1

#define LV_USE_ASSERT_NULL          1
//#define LV_USE_ASSERT_MEM_INTEGRITY 1

/* Enable Built-in Fonts */
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_30 1
//#define LV_FONT_MONTSERRAT_48 1

/*====================
   OTHERS
 *====================*/
#define LV_ATTRIBUTE_MEM_ALIGN __attribute__((aligned(4)))
#define LV_ATTRIBUTE_LARGE_RAM_ARRAY


#endif /*LV_CONF_H*/

#endif /*End of "Content enable"*/