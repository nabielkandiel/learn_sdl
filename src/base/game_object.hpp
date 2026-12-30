#pragma once

#include "nab2D/object_base.hpp"

class GameContext;
class InputManager;

// ObjectBase plus the parts that are specific to this game
class GameObject : public ObjectBase
{
  public:
    GameObject(GameContext &context);

  protected:
    [[nodiscard]] InputManager &getInputManager() const
    {
        return *input_manager;
    }

  private:
    InputManager *input_manager{nullptr};
};
