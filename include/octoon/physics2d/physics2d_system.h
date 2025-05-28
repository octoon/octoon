#ifndef OCTOON_PHYSICS2D_SYSTEM_H_
#define OCTOON_PHYSICS2D_SYSTEM_H_

#include <memory>

#include <octoon/runtime/singleton.h>
#include <octoon/physics/physics_context.h>

namespace octoon
{
	enum class Physics2dDevice
	{
		Box2D
	};

	class OCTOON_EXPORT Physics2dSystem final
	{
		OctoonDeclareSingleton(Physics2dSystem)
	public:
		Physics2dSystem() noexcept;
		~Physics2dSystem() noexcept;

		std::shared_ptr<PhysicsContext> createContext(Physics2dDevice device);

	private:
		Physics2dSystem(const Physics2dSystem&) = delete;
		Physics2dSystem& operator=(const Physics2dSystem&) = delete;
	};
}

#endif