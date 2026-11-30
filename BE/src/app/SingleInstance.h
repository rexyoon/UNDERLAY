#pragma once
#include <windows.h>
#include "core/Win32Handle.h"
namespace underlay::app {
class SingleInstance {
public:
  SingleInstance();
    bool IsFirst() const{return isFirst_;}
    void NotifyExisting() const;
    static UINT ActivateMessage();
private:
    core::UniqueHandle mutex_;
    bool isFirst_ = false;
};
}