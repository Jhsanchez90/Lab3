/// \file GameDefines.h
/// \brief Game specific defines.

#pragma once

#include "Defines.h"

/// \brief Sprite type.
///
/// Note: NUM_SPRITES must be last.

enum class eSprite : UINT {
     Background,
     Brick,
     Ball,
     Paddle,
     Size // MUST BE LAST
};  //eSprite
