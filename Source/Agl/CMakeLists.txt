add_definitions(-DAGL_EXPORTS=1)
add_definitions(-DUNICODE=1)
add_definitions(-D_UNICODE=1)
add_definitions(-DNOMINMAX=1)

set (COMMON_HEADER
	Public/Common/GraphicsApiResource.h
	Public/Common/IAgl.h
	Public/Common/ICommandList.h
	Public/Common/IResourceManager.h)

set (COMMON_SOURCE
	Private/Common/GraphicsApiResource.cpp)

set (CONFIG_HEADER
	Public/Config/DefaultAglConfig.h)

set (CONFIG_SOURCE
	Private/Config/DefaultAglConfig.cpp)

set (CORE_SOURCE
	Private/Core/Agl.cpp
	Private/Core/dllmain.cpp
	Private/Core/ModuleInit.cpp)

set (D3D11_RENDER_RESOURCE_HEADER
	Public/D3D11/D3D11BlendState.h
	Public/D3D11/D3D11Buffer.h
	Public/D3D11/D3D11CommandList.h
	Public/D3D11/D3D11DepthStencilState.h
	Public/D3D11/D3D11PipelineState.h
	Public/D3D11/D3D11Query.h
	Public/D3D11/D3D11RasterizerState.h
	Public/D3D11/D3D11ResourceManager.h
	Public/D3D11/D3D11ResourceViews.h
	Public/D3D11/D3D11SamplerState.h
	Public/D3D11/D3D11Shaders.h
	Public/D3D11/D3D11StateCache.h
	Public/D3D11/D3D11Texture.h
	Public/D3D11/D3D11VetexLayout.h
	Public/D3D11/D3D11Viewport.h)

set (D3D11_RENDER_RESOURCE_SOURCE
	Private/D3D11/D3D11BlendState.cpp
	Private/D3D11/D3D11Buffer.cpp
	Private/D3D11/D3D11CommandList.cpp
	Private/D3D11/D3D11DepthStencilState.cpp
	Private/D3D11/D3D11PipelineState.cpp
	Private/D3D11/D3D11Query.cpp
	Private/D3D11/D3D11RasterizerState.cpp
	Private/D3D11/D3D11ResourceManager.cpp
	Private/D3D11/D3D11ResourceViews.cpp
	Private/D3D11/D3D11SamplerState.cpp
	Private/D3D11/D3D11Shaders.cpp
	Private/D3D11/D3D11StateCache.cpp
	Private/D3D11/D3D11Texture.cpp
	Private/D3D11/D3D11VetexLayout.cpp
	Private/D3D11/D3D11Viewport.cpp)

set (D3D11_SOURCE
	Private/D3D11/D3D11Api.cpp
	Public/D3D11/D3D11Api.h)

set (D3D11_UTILITY
	Private/D3D11/D3D11FlagConvertor.cpp
	Public/D3D11/D3D11FlagConvertor.h)

set (D3D12_RENDER_RESOURCE_HEADER
    Public/D3D12/D3D12AccelerationStructure.h
	Public/D3D12/D3D12BarrierBatcher.h
	Public/D3D12/D3D12BindlessManager.h
	Public/D3D12/D3D12BlendState.h
	Public/D3D12/D3D12Buffer.h
	Public/D3D12/D3D12CommandList.h
	Public/D3D12/D3D12DepthStencilState.h
	Public/D3D12/D3D12DescriptorHeapAllocator.h
	Public/D3D12/D3D12FrameResourceCollection.h
	Public/D3D12/D3D12GlobalDescriptorHeap.h
	Public/D3D12/D3D12HeapAllocator.h
	Public/D3D12/D3D12NullDescriptor.h
	Public/D3D12/D3D12PipelineCache.h
	Public/D3D12/D3D12PipelineState.h
	Public/D3D12/D3D12Query.h
	Public/D3D12/D3D12RasterizerState.h
	Public/D3D12/D3D12RaytracingPipelineState.h
	Public/D3D12/D3D12RaytracingShaderTable.h
	Public/D3D12/D3D12ResourceAllocator.h
	Public/D3D12/D3D12ResourceManager.h
	Public/D3D12/D3D12ResourceUploader.h
	Public/D3D12/D3D12ResourceViews.h
	Public/D3D12/D3D12RootSignature.h
	Public/D3D12/D3D12SamplerState.h
	Public/D3D12/D3D12Shaders.h
	Public/D3D12/D3D12Texture.h
	Public/D3D12/D3D12VertexLayout.h
	Public/D3D12/D3D12Viewport.h)

set (D3D12_RENDER_RESOURCE_SOURCE
    Private/D3D12/D3D12AccelerationStructure.cpp
	Private/D3D12/D3D12BarrierBatcher.cpp
	Private/D3D12/D3D12BindlessManager.cpp
	Private/D3D12/D3D12BlendState.cpp
	Private/D3D12/D3D12Buffer.cpp
	Private/D3D12/D3D12CommandList.cpp
	Private/D3D12/D3D12DepthStencilState.cpp
	Private/D3D12/D3D12DescriptorHeapAllocator.cpp
	Private/D3D12/D3D12FrameResourceCollection.cpp
	Private/D3D12/D3D12GlobalDescriptorHeap.cpp
	Private/D3D12/D3D12HeapAllocator.cpp
	Private/D3D12/D3D12NullDescriptor.cpp
	Private/D3D12/D3D12PipelineCache.cpp
	Private/D3D12/D3D12PipelineState.cpp
	Private/D3D12/D3D12Query.cpp
	Private/D3D12/D3D12RasterizerState.cpp
	Private/D3D12/D3D12RaytracingPipelineState.cpp
	Private/D3D12/D3D12RaytracingShaderTable.cpp
	Private/D3D12/D3D12ResourceAllocator.cpp
	Private/D3D12/D3D12ResourceManager.cpp
	Private/D3D12/D3D12ResourceUploader.cpp
	Private/D3D12/D3D12ResourceViews.cpp
	Private/D3D12/D3D12RootSignature.cpp
	Private/D3D12/D3D12SamplerState.cpp
	Private/D3D12/D3D12Shaders.cpp
	Private/D3D12/D3D12Texture.cpp
	Private/D3D12/D3D12VertexLayout.cpp
	Private/D3D12/D3D12Viewport.cpp)

set (D3D12_SOURCE
	Private/D3D12/D3D12Api.cpp
	Public/D3D12/D3D12Api.h)

set (D3D12_UTILITY
	Private/D3D12/D3D12FlagConvertor.cpp
	Public/D3D12/D3D12FlagConvertor.h)

set (DXC_SOURCE
	../../ThirdParty/DXC/inc/d3d12shader.h
	../../ThirdParty/DXC/inc/dxcapi.h
	../../ThirdParty/DXC/inc/dxcerrors.h
	../../ThirdParty/DXC/inc/dxcisense.h)

set (DXGI_SOURCE
	Public/DXGI/DxgiFlagConvertor.h
	Public/DXGI/DxgiSwapchain.h)

set (RENDER_RESOURCE_HEADER
    Public/RenderResource/AccelerationStructure.h
	Public/RenderResource/Buffer.h
	Public/RenderResource/Canvas.h
	Public/RenderResource/GlobalConstantBuffers.h
	Public/RenderResource/GpuResource.h
	Public/RenderResource/PipelineState.h
	Public/RenderResource/Query.h
	Public/RenderResource/RaytracingPipelineState.h
	Public/RenderResource/RaytracingShaderTable.h
	Public/RenderResource/ResourceViews.h
	Public/RenderResource/ShaderBindings.h
	Public/RenderResource/ShaderParameterInfo.h
	Public/RenderResource/ShaderParameterMap.h
	Public/RenderResource/ShaderResource.h
	Public/RenderResource/Texture.h
	Public/RenderResource/Viewport.h)

set (RENDER_RESOURCE_SOURCE
    Private/RenderResource/AccelerationStructure.cpp
	Private/RenderResource/Buffer.cpp
	Private/RenderResource/Canvas.cpp
	Private/RenderResource/GlobalConstantBuffers.cpp
	Private/RenderResource/PipelineState.cpp
	Private/RenderResource/Query.cpp
	Private/RenderResource/RaytracingPipelineState.cpp
	Private/RenderResource/RaytracingShaderTable.cpp
	Private/RenderResource/ResourceViews.cpp
	Private/RenderResource/ShaderParameterMap.cpp
	Private/RenderResource/ShaderResource.cpp
	Private/RenderResource/Texture.cpp
	Private/RenderResource/Viewport.cpp)

set (SHADER_COMPILER_HEADER
	Public/ShaderCompiler/ShaderCompiler.h)

set (SHADER_COMPILER_SOURCE
	Private/ShaderCompiler/ShaderCompiler.cpp)

set (VULKAN_SOURCE
	Public/Vulkan/VulkanApi.h
	Private/Vulkan/VulkanApi.cpp)

set (VULKAN_RENDER_RESOURCE_HEADER
	Public/Vulkan/VulkanBarrierBatcher.h
	Public/Vulkan/VulkanBlendState.h
	Public/Vulkan/VulkanBuffer.h
	Public/Vulkan/VulkanCommandList.h
	Public/Vulkan/VulkanDepthStencilState.h
	Public/Vulkan/VulkanDescriptorPool.h
	Public/Vulkan/VulkanFrameResourceCollection.h
	Public/Vulkan/VulkanPipelineCache.h
	Public/Vulkan/VulkanPipelineLayout.h
	Public/Vulkan/VulkanPipelineState.h
	Public/Vulkan/VulkanQuery.h
	Public/Vulkan/VulkanRasterizerState.h
	Public/Vulkan/VulkanResourceManager.h
	Public/Vulkan/VulkanResourceUploader.h
	Public/Vulkan/VulkanResourceVeiws.h
	Public/Vulkan/VulkanSamplerState.h
	Public/Vulkan/VulkanShaders.h
	Public/Vulkan/VulkanSwapchain.h
	Public/Vulkan/VulkanTexture.h
	Public/Vulkan/VulkanVertexLayout.h
	Public/Vulkan/VulkanViewport.h)

set (VULKAN_RENDER_RESOURCE_SOURCE
	Private/Vulkan/VulkanBarrierBatcher.cpp
	Private/Vulkan/VulkanBlendState.cpp
	Private/Vulkan/VulkanBuffer.cpp
	Private/Vulkan/VulkanCommandList.cpp
	Private/Vulkan/VulkanDepthStencilState.cpp
	Private/Vulkan/VulkanDescriptorPool.cpp
	Private/Vulkan/VulkanFrameResourceCollection.cpp
	Private/Vulkan/VulkanPipelineCache.cpp
	Private/Vulkan/VulkanPipelineLayout.cpp
	Private/Vulkan/VulkanPipelineState.cpp
	Private/Vulkan/VulkanQuery.cpp
	Private/Vulkan/VulkanRasterizerState.cpp
	Private/Vulkan/VulkanResourceManager.cpp
	Private/Vulkan/VulkanResourceUploader.cpp
	Private/Vulkan/VulkanResourceVeiws.cpp
	Private/Vulkan/VulkanSamplerState.cpp
	Private/Vulkan/VulkanShaders.cpp
	Private/Vulkan/VulkanSwapchain.cpp
	Private/Vulkan/VulkanTexture.cpp
	Private/Vulkan/VulkanVertexLayout.cpp
	Private/Vulkan/VulkanViewport.cpp)

set (VULKAN_UTILITY
	Private/Vulkan/VulkanFlagConverter.cpp
	Public/Vulkan/VulkanFlagConverter.h)

source_group("Config" FILES ${CONFIG_HEADER} ${CONFIG_SOURCE})
source_group("Direct11\\RenderResource" FILES ${D3D11_RENDER_RESOURCE_HEADER} ${D3D11_RENDER_RESOURCE_SOURCE})
source_group("Direct11" FILES ${D3D11_SOURCE})
source_group("Direct11\\Utility" FILES ${D3D11_UTILITY})
source_group("Direct12\\RenderResource" FILES ${D3D12_RENDER_RESOURCE_HEADER} ${D3D12_RENDER_RESOURCE_SOURCE})
source_group("Direct12" FILES ${D3D12_SOURCE})
source_group("Direct12\\Utility" FILES ${D3D12_UTILITY})
source_group("DXC" FILES ${DXC_SOURCE})
source_group("DXGI" FILES ${DXGI_SOURCE})
source_group("RenderCommon" FILES ${COMMON_HEADER} ${COMMON_SOURCE})
source_group("RenderResource" FILES ${RENDER_RESOURCE_HEADER} ${RENDER_RESOURCE_SOURCE})
source_group("Vulkan" FILES ${VULKAN_SOURCE})
source_group("Vulkan\\RenderResource" FILES ${VULKAN_RENDER_RESOURCE_HEADER} ${VULKAN_RENDER_RESOURCE_SOURCE})
source_group("Vulkan\\Utility" FILES ${VULKAN_UTILITY})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
link_directories(${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

add_library(Agl SHARED 	${COMMON_HEADER}
						${COMMON_SOURCE}
						${CONFIG_HEADER}
						${CONFIG_SOURCE}
						${CORE_SOURCE}
						${D3D11_RENDER_RESOURCE_HEADER}
						${D3D11_RENDER_RESOURCE_SOURCE}
						${D3D11_SOURCE}
						${D3D11_UTILITY}
						${D3D12_RENDER_RESOURCE_HEADER}
						${D3D12_RENDER_RESOURCE_SOURCE}
						${D3D12_SOURCE}
						${D3D12_UTILITY}
						${DXC_SOURCE}
						${DXGI_SOURCE}
						${RENDER_RESOURCE_HEADER}
						${RENDER_RESOURCE_SOURCE}
						${SHADER_COMPILER_HEADER}
						${SHADER_COMPILER_SOURCE})

target_include_directories(Agl
PUBLIC
    ./Public
	./Public/Common
	./Public/RenderResource
PRIVATE
	./../../ThirdParty/DXC/inc
	./../../ThirdParty/PIX/Include
	./Public/D3D11
	./Public/D3D12
	./Public/DXGI)

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
target_link_directories(Agl
PRIVATE
	./../../ThirdParty/DXC/lib/x64
	./../../ThirdParty/PIX/lib/x64)
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
target_link_directories(Agl
PRIVATE
	./../../ThirdParty/DXC/lib/x86)
endif()

set (DIRECT3D_LIBRARY
	"d3d11.lib"
	"d3d12.lib"
	"d3dcompiler.lib"
	"dxcompiler.lib"
	"dxguid.lib"
	"dxgi.lib")

set (PIX_LIBRARY
	"WinPixEventRuntime.lib"
	"WinPixEventRuntime_UAP.lib")

target_link_libraries(Agl
PRIVATE
	Core
	Engine
	DirectX-Headers
	DirectXTex
	${DIRECT3D_LIBRARY}
	${PIX_LIBRARY})

target_precompile_headers(Agl
PUBLIC
	${COMMON_HEADER}
	${CONFIG_HEADER}
	${RENDER_RESOURCE_HEADER}
PRIVATE
	${D3D11_RENDER_RESOURCE_HEADER}
	${D3D12_RENDER_RESOURCE_HEADER})

if(Vulkan_FOUND)
target_link_libraries(Agl
PRIVATE
	Vulkan::Vulkan
	spirv-cross-core)

target_sources(Agl
PUBLIC
PRIVATE
	${VULKAN_RENDER_RESOURCE_HEADER}
	${VULKAN_RENDER_RESOURCE_SOURCE}
	${VULKAN_SOURCE}
	${VULKAN_UTILITY})

target_include_directories(Agl
PUBLIC
PRIVATE
	./Public/Vulkan)

target_compile_definitions(Agl
PRIVATE
	HAS_VULKAN)

target_precompile_headers(Agl
PRIVATE
	${VULKAN_RENDER_RESOURCE_HEADER})
endif()

if(CMAKE_SIZEOF_VOID_P EQUAL 8)
add_custom_command(TARGET Agl POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/\$\(Configuration\)/Agl.dll" "${CMAKE_SOURCE_DIR}/Program/Binaries/Agl.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x64/dxcompiler.dll" "${CMAKE_SOURCE_DIR}/Program/Binaries/dxcompiler.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x64/dxil.dll" "${CMAKE_SOURCE_DIR}/Program/Binaries/dxil.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x64/dxcompiler.dll" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/\$\(Configuration\)/dxcompiler.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x64/dxil.dll" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/\$\(Configuration\)/dxil.dll")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
add_custom_command(TARGET Agl POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/\$\(Configuration\)/Agl.dll" "${CMAKE_SOURCE_DIR}/Program/Binaries/Agl.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x86/dxcompiler.dll" "${CMAKE_SOURCE_DIR}/Program/Binaries/dxcompiler.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x86/dxil.dll" "${CMAKE_SOURCE_DIR}/Program/Binaries/dxil.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x86/dxcompiler.dll" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/\$\(Configuration\)/dxcompiler.dll"
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ThirdParty/DXC/bin/x86/dxil.dll" "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/\$\(Configuration\)/dxil.dll")
endif()
