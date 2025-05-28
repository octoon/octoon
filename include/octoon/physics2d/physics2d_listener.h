#ifndef OCTOON_PHYSICS2D_LISTENER_H_
#define OCTOON_PHYSICS2D_LISTENER_H_

#include <octoon/runtime/platform.h>
#include <octoon/physics2d/physics2d_type.h>

namespace octoon
{
	class OCTOON_EXPORT Physics2dListener
	{
	public:
		Physics2dListener() noexcept = default;
		virtual ~Physics2dListener() noexcept = default;

		virtual void onFetchResult() noexcept;

	private:
		Physics2dListener(const Physics2dListener&) = delete;
		Physics2dListener& operator=(const Physics2dListener&) = delete;
	};
}

#endif