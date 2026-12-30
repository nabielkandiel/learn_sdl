#pragma once

#include "common/CommonEnums.hpp"
#include "nab2D/input_manager_base.hpp"

// InputManagerBase set up with the input states of this game
class InputManager : public InputManagerBase<InputState>
{
  public:
    InputManager() : InputManagerBase(InputState::PLAYING) {}
};
