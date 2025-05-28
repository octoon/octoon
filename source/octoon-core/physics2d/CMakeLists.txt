SET(LIB_OUTNAME physics2d)

SET(HEADER_PATH ${OCTOON_PATH_HEADER}/${LIB_OUTNAME})
SET(SOURCE_PATH ${OCTOON_PATH_SOURCE}/octoon-core/${LIB_OUTNAME})

SET(SOURCE_LIST
	${HEADER_PATH}/physics2d_type.h
	${HEADER_PATH}/physics2d_system.h
	${SOURCE_PATH}/physics2d_system.cpp
	${HEADER_PATH}/physics2d_context.h
	${SOURCE_PATH}/physics2d_context.cpp
	${HEADER_PATH}/physics2d_scene.h
	${SOURCE_PATH}/physics2d_scene.cpp
	${HEADER_PATH}/physics2d_rigidbody.h
	${SOURCE_PATH}/physics2d_rigidbody.cpp
	${HEADER_PATH}/physics2d_listener.h
	${SOURCE_PATH}/physics2d_listener.cpp

	${HEADER_PATH}/physics2d_shape.h
	${SOURCE_PATH}/physics2d_shape.cpp
	${HEADER_PATH}/physics2d_sphere_shape.h
	${SOURCE_PATH}/physics2d_sphere_shape.cpp
	${HEADER_PATH}/physics2d_box_shape.h
	${SOURCE_PATH}/physics2d_box_shape.cpp
	${HEADER_PATH}/physics2d_capsule_shape.h
	${SOURCE_PATH}/physics2d_capsule_shape.cpp

	${HEADER_PATH}/physics2d_joint.h
	${SOURCE_PATH}/physics2d_joint.cpp
	${HEADER_PATH}/physics2d_fixed_joint.h
	${SOURCE_PATH}/physics2d_fixed_joint.cpp
	${HEADER_PATH}/physics2d_configurable_joint.h
	${SOURCE_PATH}/physics2d_configurable_joint.cpp

	${HEADER_PATH}/physics2d_cloth.h
	${SOURCE_PATH}/physics2d_cloth.cpp
)
SOURCE_GROUP("physics2d" FILES ${SOURCE_LIST})

SET(BOX2D_SOURCE_LIST
	${SOURCE_PATH}/box2d/box2d_type.h
	${SOURCE_PATH}/box2d/box2d_context.h
	${SOURCE_PATH}/box2d/box2d_context.cpp
	${SOURCE_PATH}/box2d/box2d_scene.h
	${SOURCE_PATH}/box2d/box2d_scene.cpp
	${SOURCE_PATH}/box2d/box2d_rigidbody.h
	${SOURCE_PATH}/box2d/box2d_rigidbody.cpp

	${SOURCE_PATH}/box2d/box2d_shape.h
	${SOURCE_PATH}/box2d/box2d_shape.cpp
	${SOURCE_PATH}/box2d/box2d_sphere_shape.h
	${SOURCE_PATH}/box2d/box2d_sphere_shape.cpp
	${SOURCE_PATH}/box2d/box2d_box_shape.h
	${SOURCE_PATH}/box2d/box2d_box_shape.cpp
	${SOURCE_PATH}/box2d/box2d_capsule_shape.h
	${SOURCE_PATH}/box2d/box2d_capsule_shape.cpp

	${SOURCE_PATH}/box2d/box2d_joint.h
	${SOURCE_PATH}/box2d/box2d_joint.cpp
	${SOURCE_PATH}/box2d/box2d_fixed_joint.h
	${SOURCE_PATH}/box2d/box2d_fixed_joint.cpp
	${SOURCE_PATH}/box2d/box2d_configurable_joint.h
	${SOURCE_PATH}/box2d/box2d_configurable_joint.cpp
)
SOURCE_GROUP("physics2d\\box2d" FILES ${BOX2D_SOURCE_LIST})

LIST(APPEND PHYSICS_LIST ${SOURCE_LIST} ${BOX2D_SOURCE_LIST})