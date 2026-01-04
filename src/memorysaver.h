/**
 * ArduCAM Memory Saver Configuration
 * 
 * This file configures which camera module is being used.
 * Only enable ONE camera type at a time.
 */

#ifndef MEMORYSAVER_H
#define MEMORYSAVER_H

// ============================================
// Camera Module Selection
// Only uncomment ONE camera module
// ============================================

// OV5642 - 5MP Camera (Our selected module)
#define OV5642_CAM
#define OV5642_MINI_5MP
//#define OV5642_MINI_5MP_BIT_ROTATION_FIXED

// Other camera options (keep commented)
//#define OV2640_CAM
//#define OV3640_CAM
//#define OV5640_CAM
//#define OV7660_CAM
//#define OV7670_CAM
//#define OV7675_CAM
//#define OV7725_CAM
//#define MT9D111_CAM
//#define MT9D111A_CAM
//#define MT9M112_CAM
//#define MT9V111_CAM
//#define MT9M001_CAM
//#define MT9T112_CAM
//#define MT9V034_CAM

#endif // MEMORYSAVER_H

