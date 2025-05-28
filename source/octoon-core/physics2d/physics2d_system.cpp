#include <octoon/physics2d/physics2d_system.h>
#include <octoon/runtime/except.h>

#include "box2d/box2d_context.h"

namespace octoon
{
	OctoonImplementSingleton(Physics2dSystem)

	Physics2dSystem::Physics2dSystem() noexcept
	{
	}

	Physics2dSystem::~Physics2dSystem() noexcept
	{
	}

	std::shared_ptr<Physics2dContext> Physics2dSystem::createContext(Physics2dDevice device)
	{
		if (device == Physics2dDevice::Box2D)
			return std::make_shared<Box2dContext>();
		else
			throw not_implemented::create("Not implemented yet");
	}
}