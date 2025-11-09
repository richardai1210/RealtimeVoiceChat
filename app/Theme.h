
#pragma once
#include "pch.h"
namespace Theme {
    inline void EnableDark() {
        CMFCVisualManagerWindows::SetStyle(CMFCVisualManagerWindows::VisualManagerWindowsStyle::VS2012_Dark);
        CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
    }
}
