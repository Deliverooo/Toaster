#pragma once

#include <span>

#include "toast_render.hpp"

#include "toast_gpu/fwd.hpp"
#include "toast_lib/array.hpp"

#include "toast_lib/handle.hpp"
#include "toast_lib/initialiser_list.hpp"
#include "toast_lib/vector.hpp"

#include "toast_math/math_vector.hpp"

namespace toaster::rnd
{
	TST_DECLARE_HANDLE(Material, TST_RENDER_API);

	struct TST_RENDER_API MeshVertex
	{
		math::Float3 position;
		math::Float3 normal;
		math::Float3 tangent;
		math::Float3 bitangent;
		math::Float2 texCoord;
	};

	constexpr uint32 c_maxVertexBones{4u};

	struct TST_RENDER_API SkinningWeightData
	{
		Array<uint32, c_maxVertexBones>  boneIds;
		Array<float32, c_maxVertexBones> boneWeights; // Can be interpreted as a float4 in shaders
	};

	// These can be packed into uint8s
	constexpr uint8 c_maxMeshletVertices{64u};
	constexpr uint8 c_maxMeshletTriangles{128u};

	struct TST_RENDER_API Meshlet
	{
		math::Float4 boundingSphere{0.0f, 0.0f, 0.0f, 1.0f};

		uint32 vertexOffset{0u};
		uint32 triangleOffset{0u};

		uint8 vertexCount{0u};
		uint8 triangleCount{0u};

		// Index into a per-mesh material array.
		// Because I don't want to hard code materials inside of the mesh system, you will have to provide a custom per-mesh material indirection table
		uint16 materialIndex{0u}; // Unless your mesh has > 65,535 materials, you should be ok with a uint16
	};

	// For now, the max number of lods per mesh is fixed at 3
	constexpr uint32 c_maxMeshLODCount{3u};

	struct MeshLOD
	{
		uint32 firstMeshlet{0u}; // 0 for LOD 0 because this is relative to meshletBufferOffset
		uint32 meshletCount{0u};
	};

	// This is immutable and covers both static and skinned meshes
	struct TST_RENDER_API MeshMetadata
	{
		math::Float4 boundingSphere{0.0f, 0.0f, 0.0f, 1.0f};

		uint32                            lodCount; // A mesh may have less than c_maxMeshLODCount LODs
		Array<MeshLOD, c_maxMeshLODCount> lods;

		uint32 vertexBufferOffset{0u};
		uint32 meshletBufferOffset{0u};
		uint32 meshletVertexBufferOffset{0u};
		uint32 meshletTriangleBufferOffset{0u};

		uint8 vertexBufferPageSlot{0u};
		uint8 meshletBufferPageSlot{0u};
		uint8 meshletVertexBufferPageSlot{0u};
		uint8 meshletTriangleBufferPageSlot{0u};
	};

	struct TST_RENDER_API _PageAllocation
	{
		gpu::BufferHandle            buffer{nullptr};
		gpu::VirtualAllocationHandle allocation{nullptr};
		uint64                       offset{0u};
		uint32                       pageId{0u};
		uint32                       heapSlot{UINT32_MAX};
	};

	struct TST_RENDER_API StaticMesh
	{
		_PageAllocation vertexBufferAllocation;
		_PageAllocation meshletBufferAllocation;
		_PageAllocation meshletVertexBufferAllocation;
		_PageAllocation meshletTriangleBufferAllocation;
		uint32          metadataIndex;

		math::Float4 boundingSphere{0.0f, 0.0f, 0.0f, 1.0f};
	};

	TST_DECLARE_HANDLE(StaticMesh, TST_RENDER_API);

	struct TST_RENDER_API DynamicMesh
	{
		_PageAllocation vertexBufferAllocation;
		_PageAllocation skinningWeightDataAllocation;
		_PageAllocation meshletBufferAllocation;
		_PageAllocation meshletVertexBufferAllocation;
		_PageAllocation meshletTriangleBufferAllocation;
		uint32          metadataIndex;

		// Bounding sphere for the bind pose
		math::Float4 boundingSphere{0.0f, 0.0f, 0.0f, 1.0f};
	};

	TST_DECLARE_HANDLE(DynamicMesh, TST_RENDER_API);

	struct TST_RENDER_API MeshManager;

	// All the context the mesh manager needs to operate
	struct TST_RENDER_API MeshManagerDesc
	{
		gpu::GPUContext *                 gpuCtx{nullptr};
		gpu::AllocationContext *          allocCtx{nullptr};
		gpu::UploadContext *              uploadCtx{nullptr};
		gpu::FrameContext *               frameCtx{nullptr};
		gpu::ResourceDescriptorHeapHandle resourceHeap{nullptr};
	};

	auto TST_RENDER_API mesh_mngr_create(const MeshManagerDesc &p_desc) -> MeshManager *;
	auto TST_RENDER_API mesh_mngr_destroy(MeshManager *p_mngr) -> void;
	auto TST_RENDER_API mesh_mngr_get_mesh_metadata_buffer_address(const MeshManager *p_mngr) -> gpu::DeviceAddress;

	#pragma region static

	auto TST_RENDER_API static_mesh_register(MeshManager *p_mngr) -> StaticMeshHandle;
	auto TST_RENDER_API TST_MATH_CALLCONV static_mesh_upload_data(MeshManager *p_mngr, StaticMeshHandle p_static_mesh, gpu::StateTrackerHandle p_state_tracker,
																  InitialiserList<const MeshVertex> p_vertices, InitialiserList<const Meshlet> p_meshlets,
																  InitialiserList<const uint32> p_meshlet_vertices, InitialiserList<const uint8> p_meshlet_indices,
																  InitialiserList<const MeshLOD> p_mesh_lods, math::Vector p_bounding_sphere) -> void;
	auto TST_RENDER_API TST_MATH_CALLCONV static_mesh_create(MeshManager *p_mngr, gpu::StateTrackerHandle p_state_tracker, InitialiserList<const MeshVertex> p_vertices,
															 InitialiserList<const Meshlet> p_meshlets, InitialiserList<const uint32> p_meshlet_vertices,
															 InitialiserList<const uint8> p_meshlet_indices, InitialiserList<const MeshLOD> p_mesh_lods,
															 math::Vector p_bounding_sphere) -> StaticMeshHandle;
	auto TST_RENDER_API static_mesh_destroy(MeshManager *p_mngr, StaticMeshHandle p_static_mesh) -> void;

	auto TST_RENDER_API static_mesh_get(const MeshManager *p_mngr, StaticMeshHandle p_static_mesh) -> const StaticMesh &;
	auto TST_RENDER_API static_mesh_get(MeshManager *p_mngr, StaticMeshHandle p_static_mesh) -> StaticMesh &;
	auto TST_RENDER_API static_mesh_try_get(const MeshManager *p_mngr, StaticMeshHandle p_static_mesh) -> const StaticMesh *;
	auto TST_RENDER_API static_mesh_try_get(MeshManager *p_mngr, StaticMeshHandle p_static_mesh) -> StaticMesh *;

	#pragma endregion
}
