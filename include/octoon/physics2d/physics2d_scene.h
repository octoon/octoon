#ifndef OCTOON_PHYSICS2D_SCENE_H_
#define OCTOON_PHYSICS2D_SCENE_H_

#include <memory>

#include <octoon/runtime/platform.h>
#include <octoon/math/math.h>

#include <octoon/physics2d/physics2d_type.h>
#include <octoon/physics2d/physics2d_rigidbody.h>

namespace octoon
{
	struct OCTOON_EXPORT Physics2dSceneDesc
	{
	public:
		math::float3 gravity;
		Physics2dSceneDesc()
			:gravity(0.f, -9.8f, 0.f) {}
	};

	class OCTOON_EXPORT Physics2dScene
	{
	public:
		Physics2dScene() noexcept;
		virtual ~Physics2dScene() noexcept;

		virtual void setGroundEnable(bool value) noexcept = 0;
		virtual bool getGroundEnable() const noexcept = 0;

		virtual void setMaxSubStepCount(int numSubSteps) noexcept = 0;
		virtual int getMaxSubStepCount() noexcept = 0;

		virtual void setGravity(const math::float3& gravity) noexcept = 0;
		virtual math::float3 getGravity() const noexcept = 0;

		virtual void addRigidbody(std::shared_ptr<Physics2dRigidbody> rigidbody) = 0;
		virtual void removeRigidbody(std::shared_ptr<Physics2dRigidbody> rigidbody) = 0;

		virtual void addConstraint(std::shared_ptr<Physics2dJoint> joint) = 0;
		virtual void removeConstraint(std::shared_ptr<Physics2dJoint> joint) = 0;

		virtual void setFixedTimeStep(float fixedTimeStep) noexcept = 0;
		virtual float getFixedTimeStep() noexcept = 0;

		virtual void simulate(float time) = 0;
		virtual void reset() = 0;

		virtual void fetchResults() = 0;

	private:
		Physics2dScene(const Physics2dScene&) = delete;
		Physics2dScene& operator=(const Physics2dScene&) = delete;
	};
}

#endif