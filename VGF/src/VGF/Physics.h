#pragma once

#include <box3d/box3d.h>

#include <iostream>
#include <cstdarg>
#include <thread>
#include <unordered_set>

#include "Shader.h"
#include "Log.h"

#include "PhysicsDebugRenderer.h"

namespace VGF
{

	/// @param shapeId	: the shape hit by the ray
	/// @param point		: the point of initial intersection
	/// @param normal		: the normal vector at the point of intersection
	/// @param fraction	: the fraction along the ray at the point of intersection
	/// @param userMaterialId	: the shape or triangle surface type
	struct RaycastContext
	{
		b3BodyId ignoreBody;
		b3BodyId hitBody;
		b3ShapeId shapeId;
		b3Vec3 point;
		b3Vec3 normal;
		float fraction = 1.f;
		bool hit = false;
	};

	static float RayCastCallback(b3ShapeId shapeId, b3Pos point, b3Vec3 normal, float fraction, uint64_t usermaterialId, int triangleIndex, int childIndex, void* context)
	{
		RaycastContext* myContext = static_cast<RaycastContext*>(context);
		b3BodyId bodyId = b3Shape_GetBody(shapeId);

		if (bodyId.index1 == myContext->ignoreBody.index1 && bodyId.world0 == myContext->ignoreBody.world0)
		{
			return -1.f;
		}

		myContext->hitBody = bodyId;
		myContext->shapeId = shapeId;
		myContext->point = point;
		myContext->normal = normal;
		myContext->fraction = fraction;
		myContext->hit = true;

		return fraction;
	};

	class Camera;
	class Physics
	{
	public:
		Physics();
		~Physics();

		static Physics* GetInstance() { return physics; }

		void Step(float deltaTime);
		void Update(float deltaTime);
		void DebugRender(const Camera& camera);
	
		b3WorldId worldId;
		PhysicsDebugRenderer debugRenderer;

		bool debugRenderOn = false;

	private:
		static inline Physics* physics = nullptr;
		static const VGF::Shader& GetDefaultShader(bool wireframe)
		{
			if (wireframe)
			{
				static const VGF::Shader config
				(
					VGF::Resource::Get("Shaders/debug_vert.slang"),
					VGF::Resource::Get("Shaders/debug_frag.slang"),
					VGF::Topology::LINE_LIST
				);
				return config;
			}
			else
			{
				static const VGF::Shader config
				(
					VGF::Resource::Get("Shaders/debug_vert.slang"),
					VGF::Resource::Get("Shaders/debug_frag.slang"),
					VGF::Topology::TRIANGLE_LIST
				);
				return config;
			}
		}
	};
}

