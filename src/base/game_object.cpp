#include "game_object.hpp"
#include "base/game_context.hpp"

#include <memory>

GameObject::GameObject(GameContext &context)
    : ObjectBase(context.getEntityManager()),
      input_manager(std::addressof(context.getInputManager()))
{
}
