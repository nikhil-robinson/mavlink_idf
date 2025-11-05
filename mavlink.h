#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "sdkconfig.h"

//The MAVLink protocol code generator does its own alignment, so alignment cast warnings can be ignored
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wcast-align"
#if defined(__GNUC__) && __GNUC__ >= 9
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#endif

//reduce RAM footprint
#define MAVLINK_COMM_NUM_BUFFERS 1



#if defined(CONFIG_MAVLINK_ARDUCOPILOTMEGA) && (CONFIG_MAVLINK_ARDUCOPILOTMEGA == 1)
  #include "mavlink/ardupilotmega/mavlink.h"
#elif defined(CONFIG_MAVLINK_ALL) && (CONFIG_MAVLINK_ALL == 1)
    #include "mavlink/all/mavlink.h"
#elif defined(CONFIG_MAVLINK_ASLUAV) && (CONFIG_MAVLINK_ASLUAV == 1)
    #include "mavlink/asluav/mavlink.h"
#elif defined(CONFIG_MAVLINK_AVSSUAS) && (CONFIG_MAVLINK_AVSSUAS == 1)
    #include "mavlink/avssuas/mavlink.h"
#elif defined(CONFIG_MAVLINK_COMMON) && (CONFIG_MAVLINK_COMMON == 1)
    #include "mavlink/common/mavlink.h"
#elif defined(CONFIG_MAVLINK_CSAIRLINK) && (CONFIG_MAVLINK_CSAIRLINK == 1)
    #include "mavlink/csairlink/mavlink.h"
#elif defined(CONFIG_MAVLINK_CUBEPILOT) && (CONFIG_MAVLINK_CUBEPILOT == 1)
    #include "mavlink/cubepilot/mavlink.h"
#elif defined(CONFIG_MAVLINK_DEVELOPMENT) && (CONFIG_MAVLINK_DEVELOPMENT == 1)
    #include "mavlink/development/mavlink.h"
#elif defined(CONFIG_MAVLINK_ICAROUS) && (CONFIG_MAVLINK_ICAROUS == 1)
    #include "mavlink/icarous/mavlink.h"
#elif defined(CONFIG_MAVLINK_LOWEHEISER) && (CONFIG_MAVLINK_LOWEHEISER == 1)
    #include "mavlink/loweheiser/mavlink.h"
#elif defined(CONFIG_MAVLINK_MARSH) && (CONFIG_MAVLINK_MARSH == 1)
    #include "mavlink/marsh/mavlink.h"
#elif defined(CONFIG_MAVLINK_MATRIXPILOT) && (CONFIG_MAVLINK_MATRIXPILOT == 1)
    #include "mavlink/matrixpilot/mavlink.h"
#elif defined(CONFIG_MAVLINK_MINIMAL) && (CONFIG_MAVLINK_MINIMAL == 1)
    #include "mavlink/minimal/mavlink.h"
#elif defined(CONFIG_MAVLINK_PAPARAZZI) && (CONFIG_MAVLINK_PAPARAZZI == 1)
    #include "mavlink/paparazzi/mavlink.h"
#elif defined(CONFIG_MAVLINK_PYTHON_ARRAY_TEST) && (CONFIG_MAVLINK_PYTHON_ARRAY_TEST == 1)
    #include "mavlink/python_array_test/mavlink.h"
#elif defined(CONFIG_MAVLINK_STANDARD) && (CONFIG_MAVLINK_STANDARD == 1)
    #include "mavlink/standard/mavlink.h"
#elif defined(CONFIG_MAVLINK_STORM32) && (CONFIG_MAVLINK_STORM32 == 1)
    #include "mavlink/storm32/mavlink.h"
#elif defined(CONFIG_MAVLINK_TEST) && (CONFIG_MAVLINK_TEST == 1)
    #include "mavlink/test/mavlink.h"
#elif defined(CONFIG_MAVLINK_UALBERTA) && (CONFIG_MAVLINK_UALBERTA == 1)
    #include "mavlink/ualberta/mavlink.h"
#elif defined(CONFIG_MAVLINK_UAVIONIX) && (CONFIG_MAVLINK_UAVIONIX == 1)
    #include "mavlink/uavionix/mavlink.h"
#else
    #error "No MAVLink protocol selected in sdkconfig"
#endif



#ifdef __cplusplus
}
#endif