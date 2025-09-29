/// \file Common.cpp
/// \brief Code for the class CCommon.
///
/// This file contains declarations and initial values
/// for CCommon's static member variables.

#include "Common.h"

CRenderer* CCommon::m_pRenderer = nullptr;
CObjectManager* CCommon::m_pObjectManager = nullptr;

eSoundType CCommon::m_eDownSnd = CLANG_SOUND;
eSoundType CCommon::m_eUpSnd = UMPH_SOUND;
