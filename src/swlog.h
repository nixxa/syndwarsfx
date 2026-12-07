/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file swlog.h
 *     Application debug logging macros.
 * @par Purpose:
 *     Macros to simplify logging within the application.
 * @par Comment:
 *     Any libraries should have its own collection of macros.
 * @author   Tomasz Lis
 * @date     12 Nov 2008 - 25 May 2022
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#ifndef SWLOG_H_
#define SWLOG_H_

#include "bflog.h"

#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************************/

/** Increasing verbosity. A message is written when its level is at or below sw_log_level. */
enum SwLogLevel {
    SWLOG_ERROR = 1,
    SWLOG_WARN  = 2,
    SWLOG_INFO  = 3,
    SWLOG_DEBUG = 4,
    SWLOG_TRACE = 5,
};

/** Current threshold. Defaults to SWLOG_INFO. */
extern int sw_log_level;

/** Macro for logging messages of error severity within this module. */
#define LOGERR(format,args...) do { if (SWLOG_ERROR <= sw_log_level) \
    LbErrorLog("SWFX: %s: " format "\n", __func__ , ## args); } while (0)

/** Macro for logging messages of warning severity within this module. */
#define LOGWARN(format,args...) do { if (SWLOG_WARN <= sw_log_level) \
    LbWarnLog("SWFX: %s: " format "\n", __func__ , ## args); } while (0)

/** Macro for logging messages at information severity. */
#define LOGSYNC_F(format,args...) do { if (SWLOG_INFO <= sw_log_level) \
    LbSyncLog("SWFX: %s: " format "\n", __func__ , ## args); } while (0)

/** Macro for per-step movement traces. Hidden unless the level is TRACE. */
#define LOGTRACE(format,args...) do { if (SWLOG_TRACE <= sw_log_level) \
    LbTraceLog("SWFX: %s: " format "\n", __func__ , ## args); } while (0)

/** Written when sw_log_level is DEBUG or TRACE. */
#define LOGDBG(format,args...) do { if (SWLOG_DEBUG <= sw_log_level) \
    LbDbgLog("SWFX: %s: " format "\n", __func__ , ## args); } while (0)

#ifdef DEBUG
#define LOGSYNC(format,args...) do { if (SWLOG_INFO <= sw_log_level) \
    LbSyncLog("SWFX: %s: " format "\n", __func__ , ## args); } while (0)
#else
#define LOGSYNC(format,args...)
#endif

/** Macro for messages which are only for developers and disabled in normal builds. */
#define LOGNO(format,args...)

/** Remember a short line. A crash writes the recent lines to error.log. */
void crash_note(const char *text);

/** Install the handler that appends the crash site to error.log. */
void crash_log_install(void);

/******************************************************************************/
#ifdef __cplusplus
};
#endif

#endif // SWLOG_H_
