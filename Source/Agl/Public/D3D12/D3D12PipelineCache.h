#pragma once

#include "AreaTypes.h"
#include "GraphicsApiResource.h"
#include "SizedTypes.h"
#include "TransientAllocator.h"

#include <d3d12.h>

namespace agl
{
	class Buffer;
	class ComputePipelineState;
	class D3D12GlobalDescriptorHeap;
	class DepthStencilView;
	class GlobalConstantBuffers;
	class GraphicsPipelineState;
	class RaytracingPipelineState;
	class RenderTargetView;
	class ShaderBindings;
	class Texture;

	class D3D12PipelineCache final
	{
	public:
		void Prepare();

		void BindVertexBuffer( ID3D12GraphicsCommandList6& commandList, Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* pOffsets );
		void BindIndexBuffer( ID3D12GraphicsCommandList6& commandList, Buffer* indexBuffer, uint32 indexOffset );

		void BindPipelineState( ID3D12GraphicsCommandList6& commandList, const GraphicsPipelineState* pipelineState );
		void BindPipelineState( ID3D12GraphicsCommandList6& commandList, const ComputePipelineState* pipelineState );
		void BindPipelineState( ID3D12GraphicsCommandList6& commandList, const RaytracingPipelineState* pipelineState );

		void BindBindlessResources( ID3D12GraphicsCommandList6& commandList, D3D12GlobalDescriptorHeap& descriptorHeap, GlobalConstantBuffers& globalConstantBuffers, const ShaderBindings& shaderBindings );
		void BindShaderResources( ID3D12GraphicsCommandList6& commandList, D3D12GlobalDescriptorHeap& descriptorHeap, GlobalConstantBuffers& globalConstantBuffers, const ShaderBindings& shaderBindings );

		void SetViewports( ID3D12GraphicsCommandList6& commandList, uint32 count, const CubeArea<float>* areas );
		void SetScissorRects( ID3D12GraphicsCommandList6& commandList, uint32 count, const RectangleArea<int32>* areas );
		void BindRenderTargets( ID3D12GraphicsCommandList6& commandList, RenderTargetView** pRenderTargets, uint32 renderTargetCount, DepthStencilView* depthStencil );

		D3D12PipelineCache() = default;
		~D3D12PipelineCache() = default;
		D3D12PipelineCache( const D3D12PipelineCache& ) = delete;
		D3D12PipelineCache& operator=( const D3D12PipelineCache& ) = delete;
		D3D12PipelineCache( D3D12PipelineCache&& ) = default;
		D3D12PipelineCache& operator=( D3D12PipelineCache&& ) = default;

	private:
		D3D12_VERTEX_BUFFER_VIEW m_vertexBufferViews[D3D12_IA_VERTEX_INPUT_RESOURCE_SLOT_COUNT] = {};
		uint32 m_numVertexBufferViews = 0;

		D3D12_INDEX_BUFFER_VIEW m_indexBufferView = {};

		ID3D12PipelineState* m_pipelineState = nullptr;
		ID3D12StateObject* m_stateObject = nullptr;

		D3D12_VIEWPORT m_viewports[D3D12_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE] = {};
		uint32 m_numViewports = 0;

		D3D12_RECT m_scissorRects[D3D12_VIEWPORT_AND_SCISSORRECT_OBJECT_COUNT_PER_PIPELINE] = {};
		uint32 m_numScissorRects = 0;

		RenderTargetView* m_rtvs[D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT] = {};
		uint32 m_numRenderTargets = 0;

		DepthStencilView* m_dsv = nullptr;

		ID3D12DescriptorHeap* m_descriptorHeaps[2] = {};
	};
}
