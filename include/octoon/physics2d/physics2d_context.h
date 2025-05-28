#ifndef OCTOON_PHYSICS2D_CONTEXT_H_
#define OCTOON_PHYSICS2D_CONTEXT_H_

#include <octoon/runtime/platform.h>

#include <octoon/physics2d/physics2d_scene.h>
#include <octoon/physics2d/physics2d_rigidbody.h>
#include <octoon/physics2d/physics2d_circle_shape.h>
#include <octoon/physics2d/physics2d_box_shape.h>
#include <octoon/physics2d/physics2d_edge_shape.h>
#include <octoon/physics2d/physics2d_type.h>

namespace octoon
{
	class OCTOON_EXPORT Physics2dContextDesc final
	{
	public:
		Physics2dContextDesc() noexcept;
		~Physics2dContextDesc() noexcept;
	};

	class OCTOON_EXPORT Physics2dContext
	{
	public:
		Physics2dContext() noexcept = default;
		virtual ~Physics2dContext() = default;

		virtual std::unique_ptr<Physics2dScene> createScene(const Physics2dSceneDesc& desc) = 0;
		virtual std::unique_ptr<Physics2dRigidbody> createRigidbody(const Physics2dRigidbodyDesc& desc) = 0;
		virtual std::unique_ptr<Physics2dCircleShape> createCircleShape(const Physics2dCircleShapeDesc& desc) = 0;
		virtual std::unique_ptr<Physics2dBoxShape> createBoxShape(const Physics2dBoxShapeDesc& desc) = 0;
		virtual std::unique_ptr<Physics2dEdgeShape> createEdgeShape(const Physics2dEdgeShapeDesc& desc) = 0;
		virtual std::unique_ptr<Physics2dFixedJoint> createFixedJoint(std::shared_ptr<Physics2dRigidbody> lhs, std::shared_ptr<Physics2dRigidbody> rhs) = 0;
		virtual std::unique_ptr<Physics2dConfigurableJoint> createConfigurableJoint(std::shared_ptr<Physics2dRigidbody> lhs, std::shared_ptr<Physics2dRigidbody> rhs) = 0;

	private:
		Physics2dContext(const Physics2dContext&) noexcept = delete;
		Physics2dContext& operator=(const Physics2dContext&) noexcept = delete;
	};
}

#endif