#ifndef OCTOON_PHYSICS2D_SHAPE_H_
#define OCTOON_PHYSICS2D_SHAPE_H_

#include <octoon/runtime/platform.h>
#include <octoon/math/math.h>

#include <octoon/physics2d/physics2d_scene.h>

namespace octoon
{
	class OCTOON_EXPORT Physics2dShape
	{
	public:
		Physics2dShape() noexcept;
		virtual ~Physics2dShape() noexcept;

		virtual math::float3 getCenter() = 0;
		virtual void setCenter(const math::float3& center) = 0;

		virtual math::Quaternion getQuaternion() = 0;
		virtual void setQuaternion(const math::Quaternion& center) = 0;

		virtual void setContactOffset(float offset) = 0;
		virtual float getContactOffset() const = 0;

		virtual void setRestOffset(float offset) = 0;
		virtual float getRestOffset() const = 0;

	private:
		Physics2dShape(const Physics2dShape&) noexcept = delete;
		Physics2dShape& operator=(const Physics2dShape&) noexcept = delete;
	};
}

#endif