#include "VulkanCommandList.h"

namespace agl
{
    void VulkanCommandListResource::Initialize( uint32 queueFamilyIndex )
    {
        VkCommandPoolCreateInfo poolCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
            .queueFamilyIndex = queueFamilyIndex,
        };

        VkResult result = vkCreateCommandPool( VulkanDevice(), &poolCreateInfo, nullptr, &m_commandPool );
        assert( result == VK_SUCCESS );

        VkCommandBufferAllocateInfo allocateInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
            .commandPool = m_commandPool,
            .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
            .commandBufferCount = 1,
        };

        result = vkAllocateCommandBuffers( VulkanDevice(), &allocateInfo, &m_commandBuffer );
        assert( result == VK_SUCCESS );

        VkFenceCreateInfo fenceCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
        };

        result = vkCreateFence( VulkanDevice(), &fenceCreateInfo, nullptr, &m_fence );
        assert( result == VK_SUCCESS );
    }

    void VulkanCommandListResource::Destroy()
    {
        if ( m_commandPool != VK_NULL_HANDLE )
        {
            vkDestroyCommandPool( VulkanDevice(), m_commandPool, nullptr );
            m_commandPool = VK_NULL_HANDLE;
        }

        m_commandBuffer = VK_NULL_HANDLE;

        if ( m_fence != VK_NULL_HANDLE )
        {
            vkDestroyFence( VulkanDevice(), m_fence, nullptr );
        }
    }

    void VulkanCommandListResourcePool::Initialize( uint32 queueFamilyIndex )
    {
        m_queueFamilyIndex = queueFamilyIndex;
    }

    void VulkanCommandListResourcePool::Destroy()
    {
        VulkanCommandListResource* iter = m_freeList;
        while ( iter != nullptr )
        {
            VulkanCommandListResource* next = iter->m_next;
            iter->Destroy();
            iter = next;
        }

        iter = m_runningList;
        while ( iter != nullptr )
        {
            VulkanCommandListResource* next = iter->m_next;
            iter->Destroy();
            iter = next;
        }

        m_freeList = nullptr;
        m_runningList = nullptr;
    }

    void VulkanCommandListResourcePool::Prepare()
    {
        VkDevice vulkanDevice = VulkanDevice();

        VulkanCommandListResource* iter = m_runningList;
        while ( iter != nullptr )
        {
            VulkanCommandListResource* next = iter->m_next;

            if ( vkGetFenceStatus( vulkanDevice, iter->m_fence ) == VK_SUCCESS )
            {
                SLinkedList::Remove( m_runningList, iter );
                SLinkedList::AddToHead( m_freeList, iter );
            }

            iter = next;
        }
    }

    VulkanCommandListResource& VulkanCommandListResourcePool::GetCommandList()
    {
        VulkanCommandListResource* ret = nullptr;
        if ( m_freeList == nullptr )
        {
            ret = m_allocator.Allocate();
            std::construct_at( ret );

            ret->Initialize( m_queueFamilyIndex );
        }
        else
        {
            ret = m_freeList;
            SLinkedList::Remove( m_freeList, ret );

            VkDevice vulkanDevice = VulkanDevice();
            VkResult result = vkResetCommandPool( vulkanDevice, ret->m_commandPool, 0 );
            assert( result == VK_SUCCESS );

            result = vkResetFences( vulkanDevice, 1, &ret->m_fence );
            assert( result == VK_SUCCESS );
        }

        SLinkedList::AddToHead( m_runningList, ret );
        return *ret;
    }

    void VulkanBaseCommandListImpl::Initialize()
    {
        InitializeCommandList();
    }

    void VulkanBaseCommandListImpl::Prepare()
    {
        assert( m_cmdListResource.m_fence != VK_NULL_HANDLE );
        if ( vkGetFenceStatus( VulkanDevice(), m_cmdListResource.m_fence ) == VK_SUCCESS )
        {
            InitializeCommandList();
        }
    }

    bool VulkanBaseCommandListImpl::HasCommands() const
    {
        return m_numCommands > 0;
    }

    VkQueue VulkanBaseCommandListImpl::GetCommandQueue() const
    {
        return ( m_type == CommandListType::Compute ) ? VulkanComputeQueue() : VulkanGraphicsQueue();
    }

    VkCommandBuffer VulkanBaseCommandListImpl::GetBuffer() const
    {
        return m_cmdListResource.m_commandBuffer;
    }

    VkFence VulkanBaseCommandListImpl::GetFence() const
    {
        return m_cmdListResource.m_fence;
    }

    void VulkanBaseCommandListImpl::InitializeCommandList()
    {
        m_cmdListResource = VulkanCmdPool( m_type ).GetCommandList();
        m_numCommands = 0;

        VkCommandBufferBeginInfo beginInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        };

        VkResult result = vkBeginCommandBuffer( m_cmdListResource.m_commandBuffer, &beginInfo );
        assert( result == VK_SUCCESS );
    }

    void VulkanBaseCommandListImpl::OnCommandRecorded()
    {
        ++m_numCommands;
    }

    void VulkanCopyCommandListImpl::CopyResource( Texture* dest, Texture* src, bool bAsync )
    {
        auto vulkanDest = static_cast<VulkanTexture*>( dest );
        auto vulkanSrc = static_cast<VulkanTexture*>( src );

        if ( ( vulkanDest == nullptr ) || ( vulkanSrc == nullptr ) )
        {
            return;
        }

        m_barrierBatcher.Commit( *this );

        const TextureDesc& desc = vulkanSrc->GetDesc();

        /*
        if ( bAsync )
        {

        }
        else
        */
        {
            VkImageCopy2 copyRegion = {
                .sType = VK_STRUCTURE_TYPE_IMAGE_COPY_2,
                .srcSubresource = {
                    .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                    .mipLevel = 0,
                    .baseArrayLayer = 0,
                    .layerCount = 1,
                },
                .srcOffset = {
                    .x = 0,
                    .y = 0,
                    .z = 0,
                },
                .dstSubresource = {
                    .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                    .mipLevel = 0,
                    .baseArrayLayer = 0,
                    .layerCount = 1,
                },
                .dstOffset = {
                    .x = 0,
                    .y = 0,
                    .z = 0,
                },
                .extent = {
                    .width = desc.m_width,
                    .height = desc.m_height,
                    .depth = desc.m_depth,
                },
            };

            VkCopyImageInfo2 copyInfo = {
                .sType = VK_STRUCTURE_TYPE_COPY_IMAGE_INFO_2,
                .srcImage = static_cast<VkImage>( vulkanSrc->Resource() ),
                .srcImageLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                .dstImage = static_cast<VkImage>( vulkanDest->Resource() ),
                .dstImageLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                .regionCount = 1,
                .pRegions = &copyRegion,
            };

            vkCmdCopyImage2( m_cmdListResource.m_commandBuffer, &copyInfo );

            VulkanFrameResources().RegisterResource( dest );
            VulkanFrameResources().RegisterResource( src );

            OnCommandRecorded();
        }
    }

    void VulkanCopyCommandListImpl::CopyResource( Buffer* dest, Buffer* src, bool bAsync, uint32 numByte )
    {
        auto vulkanDest = static_cast<VulkanBuffer*>( dest );
        auto vulkanSrc = static_cast<VulkanBuffer*>( src );

        if ( ( vulkanDest == nullptr ) || ( vulkanSrc == nullptr ) )
        {
            return;
        }

        m_barrierBatcher.Commit( *this );

        if ( numByte == 0 )
        {
            numByte = std::min( src->Size(), dest->Size() );
        }

        /* TODO
        if ( bAsync )
        {

        }
        else
        */
        {
            VkBufferCopy2 copyRegion = {
                .sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2,
                .srcOffset = 0,
                .dstOffset = 0,
                .size = numByte,
            };

            VkCopyBufferInfo2 copyInfo = {
                .sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2,
                .srcBuffer = vulkanSrc->Resource(),
                .dstBuffer = vulkanDest->Resource(),
                .regionCount = 1,
                .pRegions = &copyRegion,
            };

            vkCmdCopyBuffer2( m_cmdListResource.m_commandBuffer, &copyInfo );

            VulkanFrameResources().RegisterResource( dest );
            VulkanFrameResources().RegisterResource( src );

            OnCommandRecorded();
        }
    }

    void VulkanCopyCommandListImpl::UpdateSubresource( Texture* dest, const std::span<const uint8>& src, uint32 srcRowSize, bool bAsync, const CubeArea<uint32>* destArea, uint32 subresource )
    {
        m_barrierBatcher.Commit( *this );
    }

    void VulkanCopyCommandListImpl::UpdateSubresource( Buffer* dest, const std::span<const uint8>& src, bool bAsync, uint32 destOffset, uint32 numByte )
    {
        auto vulkanBuffer = static_cast<VulkanBuffer*>( dest );
        if ( vulkanBuffer == nullptr )
        {
            return;
        }

        m_barrierBatcher.Commit( *this );

        if ( numByte == 0 )
        {
            numByte = std::min( static_cast<uint32>( src.size() ), dest->Size() );
        }

        /* TODO
        if ( bAsync )
        {

        }
        else
        */
        {
            BufferDesc desc = {
                .m_stride = numByte,
                .m_count = 1,
                .m_access = ResourceAccess::Upload,
                .m_bindType = ResourceBindType::CopySource,
                .m_miscFlag = ResourceMisc::Intermediate,
                .m_format = ResourceFormat::Unknown
            };

            auto intermediate = RefStaticCast<VulkanBuffer>( Buffer::Create( desc, "Uploader.Buffer.Intermediate" ) );

            void* mappedData = intermediate->Lock().m_data;

            std::memcpy( mappedData, src.data(), numByte );

            intermediate->UnLock();

            VkBufferCopy2 copyRegion = {
                .sType = VK_STRUCTURE_TYPE_BUFFER_COPY_2,
                .srcOffset = 0,
                .dstOffset = destOffset,
                .size = numByte,
            };

            VkCopyBufferInfo2 copyInfo = {
                .sType = VK_STRUCTURE_TYPE_COPY_BUFFER_INFO_2,
                .srcBuffer = intermediate->Resource(),
                .dstBuffer = vulkanBuffer->Resource(),
                .regionCount = 1,
                .pRegions = &copyRegion,
            };

            vkCmdCopyBuffer2( GetBuffer(), &copyInfo );

            VulkanFrameResources().RegisterResource( dest );
            VulkanFrameResources().RegisterResource( intermediate.Get() );

            OnCommandRecorded();
        }
    }

    void VulkanCopyCommandListImpl::AddTransition( const ResourceTransition& transition )
    {
        m_barrierBatcher.AddTransition( transition );
    }

    void VulkanCopyCommandListImpl::AddUavBarrier( const UavBarrier& uavBarrier )
    {
        m_barrierBatcher.AddUavBarrier( uavBarrier );
    }

    void VulkanCopyCommandListImpl::PipelineBarrier( uint32 numBufferBarriers, const VkBufferMemoryBarrier2* bufferBarriers, uint32 numImageBarriers, const VkImageMemoryBarrier2* imageBarriers )
    {
        VkDependencyInfo dependencyInfo = {
            .sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO,
            .bufferMemoryBarrierCount = numBufferBarriers,
            .pBufferMemoryBarriers = bufferBarriers,
            .imageMemoryBarrierCount = numImageBarriers,
            .pImageMemoryBarriers = imageBarriers,
        };

        vkCmdPipelineBarrier2( m_cmdListResource.m_commandBuffer, &dependencyInfo );

        OnCommandRecorded();
    }

    void VulkanCopyCommandListImpl::Close()
    {
        m_barrierBatcher.Commit( *this );

        VkResult result = vkEndCommandBuffer( m_cmdListResource.m_commandBuffer );
        assert( result == VK_SUCCESS );
    }

    void VulkanCopyCommandListImpl::OnCommited()
    {
        InitializeCommandList();
    }

    void VulkanComputeCommandListImpl::Initialize()
    {
        VulkanCopyCommandListImpl::Initialize();
        m_globalConstantBuffers.Initialize();
    }

    void VulkanComputeCommandListImpl::Prepare()
    {
        assert( m_cmdListResource.m_fence != VK_NULL_HANDLE );
        if ( vkGetFenceStatus( VulkanDevice(), m_cmdListResource.m_fence ) == VK_SUCCESS )
        {
            m_stateCache.Prepare();
        }

        VulkanCopyCommandListImpl::Prepare();

        m_globalConstantBuffers.Prepare();
    }

    void VulkanComputeCommandListImpl::BindComputePipelineState( const ComputePipelineState* pipelineState )
    {
        m_stateCache.BindPipelineState( m_cmdListResource.m_commandBuffer, pipelineState );
    }

    void VulkanComputeCommandListImpl::BindShaderResources( const ShaderBindings& shaderBindings )
    {
        m_globalConstantBuffers.AddGlobalConstantBuffers( shaderBindings );

        const auto& pipelineLayout = *static_cast<VulkanPipelineLayout*>( shaderBindings.GetBindingLayoutObject() );
        auto descriptorSet = VulkanFrameDescriptorSetAllocator().Alloc( pipelineLayout );

        uint32 numBindings = shaderBindings.NumSRV() + shaderBindings.NumUAV() + shaderBindings.NumCBV() + shaderBindings.NumSampler();

        RenderFrameArray<VkWriteDescriptorSet> writeDescriptorSets;
        RenderFrameArray<VkDescriptorImageInfo> imageInfos;
        RenderFrameArray<VkDescriptorBufferInfo> bufferInfos;
        RenderFrameArray<VkBufferView> bufferViews;

        writeDescriptorSets.reserve( numBindings );
        imageInfos.reserve( numBindings );
        bufferInfos.reserve( numBindings );
        bufferViews.reserve( numBindings );

        auto AddWriteDescriptorSet = [&writeDescriptorSets, &descriptorSet](
            uint32 bindPoint,
            VkDescriptorType descriptorType,
            const VkDescriptorImageInfo* imageInfo,
            const VkDescriptorBufferInfo* bufferInfo,
            const VkBufferView* bufferView )
        {
            VkWriteDescriptorSet& writeDescriptorSet = writeDescriptorSets.emplace_back();
            writeDescriptorSet.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            writeDescriptorSet.dstSet = descriptorSet.m_descriptorSet;
            writeDescriptorSet.dstBinding = bindPoint;
            writeDescriptorSet.dstArrayElement = 0;
            writeDescriptorSet.descriptorCount = 1;
            writeDescriptorSet.descriptorType = descriptorType;
            writeDescriptorSet.pImageInfo = imageInfo;
            writeDescriptorSet.pBufferInfo = bufferInfo;
            writeDescriptorSet.pTexelBufferView = bufferView;
        };

        for ( uint32 shaderType = 0; shaderType < NumNonRTShaderTypes<uint32>; ++shaderType )
        {
            SingleShaderBindings binding = shaderBindings.GetSingleShaderBindings( static_cast<ShaderType>( shaderType ) );
            if ( binding.GetShaderType() == ShaderType::None )
            {
                continue;
            }

            const ShaderParameterInfo& parameterInfo = binding.ParameterInfo();

            for ( uint32 i = 0; i < binding.NumSRV(); ++i )
            {
                RefHandle<ShaderResourceView>& srv = binding.GetSRVStart()[i];

                VulkanFrameResources().RegisterResource( srv.Get() );
                VulkanFrameResources().RegisterResource( srv->GetOwner() );
                if ( srv->IsBuffer() )
                {
                    ShaderParameterType paramType = parameterInfo.m_srvs[i].m_type;
                    assert( ( paramType == ShaderParameterType::Buffer ) || ( paramType == ShaderParameterType::TexelBuffer ) );
                    auto vulkanBuffer = static_cast<const VulkanBuffer*>( srv->GetOwner() );

                    if ( paramType == ShaderParameterType::Buffer )
                    {
                        auto& info = bufferInfos.emplace_back();
                        info.buffer = static_cast<VkBuffer>( vulkanBuffer->Resource() );
                        info.offset = 0;
                        info.range = vulkanBuffer->Size();

                        AddWriteDescriptorSet( parameterInfo.m_srvs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nullptr, &info, nullptr );
                    }
                    else
                    {
                        auto vulkanSRV = static_cast<VulkanBufferShaderResourceView*>( srv.Get() );
                        bufferViews.emplace_back( vulkanSRV->Resource() );

                        AddWriteDescriptorSet( parameterInfo.m_srvs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, nullptr, nullptr, &bufferViews.back() );
                    }
                }
                else
                {
                    assert( parameterInfo.m_srvs[i].m_type == ShaderParameterType::Texture
                        && parameterInfo.m_srvs[i].m_access == ShaderParameterAccess::ReadOnly );
                    auto vulkanSRV = static_cast<VulkanImageShaderResourceView*>( srv.Get() );

                    auto& info = imageInfos.emplace_back();
                    info.imageView = vulkanSRV->GetImageView();
                    info.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

                    AddWriteDescriptorSet( parameterInfo.m_srvs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, &info, nullptr, nullptr );
                }
            }
        }

        for ( uint32 shaderType = 0; shaderType < NumNonRTShaderTypes<uint32>; ++shaderType )
        {
            SingleShaderBindings binding = shaderBindings.GetSingleShaderBindings( static_cast<ShaderType>( shaderType ) );
            if ( binding.GetShaderType() == ShaderType::None )
            {
                continue;
            }

            const ShaderParameterInfo& parameterInfo = binding.ParameterInfo();

            for ( uint32 i = 0; i < binding.NumUAV(); ++i )
            {
                RefHandle<UnorderedAccessView>& uav = binding.GetUAVStart()[i];

                VulkanFrameResources().RegisterResource( uav.Get() );
                VulkanFrameResources().RegisterResource( uav->GetOwner() );
                if ( uav->IsBuffer() )
                {
                    ShaderParameterType paramType = parameterInfo.m_uavs[i].m_type;
                    assert( ( paramType == ShaderParameterType::Buffer ) || ( paramType == ShaderParameterType::TexelBuffer ) );
                    auto vulkanBuffer = static_cast<const VulkanBuffer*>( uav->GetOwner() );

                    if ( paramType == ShaderParameterType::Buffer )
                    {
                        auto& info = bufferInfos.emplace_back();
                        info.buffer = static_cast<VkBuffer>( vulkanBuffer->Resource() );
                        info.offset = 0;
                        info.range = vulkanBuffer->Size();

                        AddWriteDescriptorSet( parameterInfo.m_uavs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, nullptr, &info, nullptr );
                    }
                    else
                    {
                        auto vulkanUAV = static_cast<VulkanBufferUnorderedAccessView*>( uav.Get() );
                        bufferViews.emplace_back( vulkanUAV->Resource() );

                        AddWriteDescriptorSet( parameterInfo.m_srvs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, nullptr, nullptr, &bufferViews.back() );
                    }
                }
                else
                {
                    assert( parameterInfo.m_uavs[i].m_type == ShaderParameterType::Texture
                        && parameterInfo.m_uavs[i].m_access == ShaderParameterAccess::ReadWrite );
                    auto vulkanUAV = static_cast<VulkanImageUnorderedAccessView*>( uav.Get() );

                    auto& info = imageInfos.emplace_back();
                    info.imageView = vulkanUAV->GetImageView();
                    info.imageLayout = VK_IMAGE_LAYOUT_GENERAL;

                    AddWriteDescriptorSet( parameterInfo.m_uavs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, &info, nullptr, nullptr );
                }
            }
        }

        for ( uint32 shaderType = 0; shaderType < NumNonRTShaderTypes<uint32>; ++shaderType )
        {
            SingleShaderBindings binding = shaderBindings.GetSingleShaderBindings( static_cast<ShaderType>( shaderType ) );
            if ( binding.GetShaderType() == ShaderType::None )
            {
                continue;
            }

            const ShaderParameterInfo& parameterInfo = binding.ParameterInfo();

            for ( uint32 i = 0; i < binding.NumGlobalCB(); ++i )
            {
                assert( parameterInfo.m_globalCb[i].m_type == ShaderParameterType::ConstantBuffer );
                RefHandle<Buffer>& cb = binding.GetGlobalCBStart()[i];

                VulkanFrameResources().RegisterResource( cb.Get() );

                auto& info = bufferInfos.emplace_back();
                info.buffer = static_cast<VkBuffer>( cb->Resource() );
                info.offset = 0;
                info.range = cb->Size();

                AddWriteDescriptorSet( parameterInfo.m_globalCb[i].m_bindPoint, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, nullptr, &info, nullptr );
            }

            for ( uint32 i = 0; i < binding.NumCBV(); ++i )
            {
                assert( parameterInfo.m_cbvs[i].m_type == ShaderParameterType::ConstantBuffer );
                RefHandle<Buffer>& cb = binding.GetCBVStart()[i];

                VulkanFrameResources().RegisterResource( cb.Get() );

                auto& info = bufferInfos.emplace_back();
                info.buffer = static_cast<VkBuffer>( cb->Resource() );
                info.offset = 0;
                info.range = cb->Size();

                AddWriteDescriptorSet( parameterInfo.m_cbvs[i].m_bindPoint, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, nullptr, &info, nullptr );
            }
        }

        for ( uint32 shaderType = 0; shaderType < NumNonRTShaderTypes<uint32>; ++shaderType )
        {
            SingleShaderBindings binding = shaderBindings.GetSingleShaderBindings( static_cast<ShaderType>( shaderType ) );
            if ( binding.GetShaderType() == ShaderType::None )
            {
                continue;
            }

            const ShaderParameterInfo& parameterInfo = binding.ParameterInfo();

            for ( uint32 i = 0; i < binding.NumSampler(); ++i )
            {
                RefHandle<SamplerState>& sampler = binding.GetSamplerStart()[i];

                VulkanFrameResources().RegisterResource( sampler.Get() );

                auto& info = imageInfos.emplace_back();
                info.sampler = static_cast<VulkanSamplerState*>( sampler.Get() )->Resource();

                AddWriteDescriptorSet( parameterInfo.m_samplers[i].m_bindPoint, VK_DESCRIPTOR_TYPE_SAMPLER, &info, nullptr, nullptr );
            }
        }

        auto numWriteDescriptorSet = static_cast<uint32>( writeDescriptorSets.size() );
        vkUpdateDescriptorSets( VulkanDevice(), numWriteDescriptorSet, writeDescriptorSets.data(), 0, nullptr );

        VkBindDescriptorSetsInfo bindDescriptorSetsInfo = {
            .sType = VK_STRUCTURE_TYPE_BIND_DESCRIPTOR_SETS_INFO,
            .stageFlags = pipelineLayout.GetStageFlags(),
            .layout = pipelineLayout.GetLayout(),
            .firstSet = 0,
            .descriptorSetCount = 1,
            .pDescriptorSets = &descriptorSet.m_descriptorSet,
            .dynamicOffsetCount = 0,
            .pDynamicOffsets = nullptr,
        };

        vkCmdBindDescriptorSets2( m_cmdListResource.m_commandBuffer, &bindDescriptorSetsInfo );
    }

    void VulkanComputeCommandListImpl::SetShaderValue( const ShaderParameter& parameter, const void* value )
    {
        m_globalConstantBuffers.SetShaderValue( parameter, value );
    }

    void VulkanComputeCommandListImpl::Dispatch( uint32 x, uint32 y, uint32 z )
    {
        m_barrierBatcher.Commit( *this );
        m_globalConstantBuffers.CommitShaderValue( true );
        vkCmdDispatch( m_cmdListResource.m_commandBuffer, x, y, z );
        m_globalConstantBuffers.Reset( true );

        OnCommandRecorded();
    }

    void VulkanComputeCommandListImpl::OnCommited()
    {
        VulkanCopyCommandListImpl::OnCommited();
        m_stateCache.Prepare();
    }

    void VulkanCommandListImpl::BindVertexBuffer( Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* pOffsets )
    {
        m_stateCache.BindVertexBuffer( m_cmdListResource.m_commandBuffer, vertexBuffers, startSlot, numBuffers, strides, pOffsets );
    }

    void VulkanCommandListImpl::BindIndexBuffer( Buffer* indexBuffer, uint32 indexOffset )
    {
        m_stateCache.BindIndexBuffer( m_cmdListResource.m_commandBuffer, indexBuffer, indexOffset );
    }

    void VulkanCommandListImpl::BindGraphicsPipelineState( const GraphicsPipelineState* pipelineState )
    {
        m_stateCache.BindPipelineState( m_cmdListResource.m_commandBuffer, pipelineState );
    }

    void VulkanCommandListImpl::DrawInstanced( uint32 vertexCount, uint32 numInstance, uint32 baseVertexLocation )
    {
        m_barrierBatcher.Commit( *this );
        m_globalConstantBuffers.CommitShaderValue( false );
        vkCmdDraw( m_cmdListResource.m_commandBuffer, vertexCount, numInstance, baseVertexLocation, 0 );
        m_globalConstantBuffers.Reset( false );

        OnCommandRecorded();
    }

    void VulkanCommandListImpl::DrawIndexedInstanced( uint32 indexCount, uint32 numInstance, uint32 startIndexLocation, uint32 baseVertexLocation )
    {
        m_barrierBatcher.Commit( *this );
        m_globalConstantBuffers.CommitShaderValue( false );
        vkCmdDrawIndexed( m_cmdListResource.m_commandBuffer, indexCount, numInstance, startIndexLocation, baseVertexLocation, 0 );
        m_globalConstantBuffers.Reset( false );

        OnCommandRecorded();
    }

    void VulkanCommandListImpl::DispatchMesh( uint32 x, uint32 y, uint32 z )
    {

    }

    void VulkanCommandListImpl::SetViewports( uint32 count, const CubeArea<float>* areas )
    {
        m_stateCache.SetViewports( m_cmdListResource.m_commandBuffer, count, areas );
    }

    void VulkanCommandListImpl::SetScissorRects( uint32 count, const RectangleArea<int32>* areas )
    {
        m_stateCache.SetScissorRects( m_cmdListResource.m_commandBuffer, count, areas );
    }

    void VulkanCommandListImpl::ClearRenderTarget( RenderTargetView* renderTarget )
    {
        if ( renderTarget == nullptr )
        {
            return;
        }

        m_barrierBatcher.Commit( *this );

        auto vulkanRTV = static_cast<VulkanImageRenderTargetView*>( renderTarget );
        const ColorF& clearValue = vulkanRTV->GetClearColor();

        VkClearValue vkClearValue = {
            .color = { clearValue.R(), clearValue.G(), clearValue.B(), clearValue.A() },
        };

        VkRenderingAttachmentInfo colorAttachmentInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
            .imageView = vulkanRTV->GetImageView(),
            .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
            .resolveMode = VK_RESOLVE_MODE_NONE,
            .resolveImageView = VK_NULL_HANDLE,
            .resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
            .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
            .clearValue = vkClearValue,
        };

        auto owner = static_cast<const VulkanTexture*>( vulkanRTV->GetOwner() );
        const auto& textureDesc = owner->GetDesc();

        VkRenderingInfo renderingInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
            .renderArea = {
                .offset = {
                    .x = 0,
                    .y = 0,
                },
                .extent = {
                    .width = textureDesc.m_width,
                    .height = textureDesc.m_height,
                },
            },
            .layerCount = textureDesc.m_depth,
            .colorAttachmentCount = 1,
            .pColorAttachments = &colorAttachmentInfo,
        };

        vkCmdBeginRendering( m_cmdListResource.m_commandBuffer, &renderingInfo );
        vkCmdEndRendering( m_cmdListResource.m_commandBuffer );

        OnCommandRecorded();
    }

    void VulkanCommandListImpl::BeginRenderPass( const RasterOutputAttachments& attachments )
    {
        m_stateCache.BeginRenderPass( attachments );

        m_barrierBatcher.Commit( *this );

        auto width = std::numeric_limits<uint32>::max();
        auto height = std::numeric_limits<uint32>::max();
        auto depth = std::numeric_limits<uint32>::max();
        uint32 numAttachments = 0;

        auto CollectRenderArea = [&width, &height, &depth]( const GpuResource* texture )
        {
            auto vulkanTexture = static_cast<const VulkanTexture*>( texture );
            const auto& textureDesc = vulkanTexture->GetDesc();
            width = std::min( width, textureDesc.m_width );
            height = std::min( height, textureDesc.m_height );
            depth = std::min( depth, textureDesc.m_depth );
        };

        VkRenderingAttachmentInfo colorAttachments[MaxRendertagets] = {};
        for ( auto& rtAttachment : attachments.m_rtAttachments )
        {
            auto vulkanRTV = static_cast<VulkanImageRenderTargetView*>( rtAttachment.m_view );
            if ( vulkanRTV == nullptr )
            {
                continue;
            }

            const ColorF& clearValue = vulkanRTV->GetClearColor();

            VkClearValue vkClearValue = {
                .color = { clearValue.R(), clearValue.G(), clearValue.B(), clearValue.A() },
            };

            colorAttachments[numAttachments] = {
                .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                .imageView = vulkanRTV->GetImageView(),
                .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                .resolveMode = VK_RESOLVE_MODE_NONE,
                .resolveImageView = VK_NULL_HANDLE,
                .resolveImageLayout = VK_IMAGE_LAYOUT_UNDEFINED,
                .loadOp = ( rtAttachment.m_loadAction == RasterOutputLoadAction::Clear ) ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD,
                .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
                .clearValue = vkClearValue,
            };

            CollectRenderArea( vulkanRTV->GetOwner() );

            ++numAttachments;
        }

        VkRenderingAttachmentInfo depthStencilAttachment;
        bool hasDSV = ( attachments.m_dsAttachment.m_view != nullptr );
        if ( hasDSV )
        {
            auto vulkanDSV = static_cast<VulkanImageDepthStencilView*>( attachments.m_dsAttachment.m_view );
            VkClearValue vkClearValue = {
                .depthStencil = {
                    .depth = vulkanDSV->GetDepthClearValue(),
                    .stencil = vulkanDSV->GetStencilClearValue(),
                }
            };

            depthStencilAttachment = {
                .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                .imageView = vulkanDSV->GetImageView(),
                .imageLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
                .loadOp = ( attachments.m_dsAttachment.m_loadAction == RasterOutputLoadAction::Clear ) ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD,
                .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
                .clearValue = vkClearValue,
            };

            CollectRenderArea( vulkanDSV->GetOwner() );
        }

        VkRenderingInfo renderingInfo = {
            .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
            .renderArea = {
                .offset = {
                    .x = 0,
                    .y = 0,
                },
                .extent = {
                    .width = width,
                    .height = height,
                },
            },
            .layerCount = depth,
            .colorAttachmentCount = numAttachments,
            .pColorAttachments = colorAttachments,
            .pDepthAttachment = hasDSV ? &depthStencilAttachment : nullptr,
            .pStencilAttachment = hasDSV ? &depthStencilAttachment : nullptr,
        };

        vkCmdBeginRendering( m_cmdListResource.m_commandBuffer, &renderingInfo );

        OnCommandRecorded();
    }

    void VulkanCommandListImpl::EndRenderPass()
    {
        vkCmdEndRendering( m_cmdListResource.m_commandBuffer );

        OnCommandRecorded();
    }

    void VulkanComputeCommandList::Prepare()
    {
        m_impl.Prepare();
    }

    void VulkanComputeCommandList::AddTransition( const ResourceTransition& transition )
    {
        m_impl.AddTransition( transition );
    }

    void VulkanComputeCommandList::AddUavBarrier( const UavBarrier& uavBarrier )
    {
        m_impl.AddUavBarrier( uavBarrier );
    }

    void VulkanComputeCommandList::BeginQuery( void* rawQuery )
    {
    }

    void VulkanComputeCommandList::EndQuery( void* rawQuery )
    {
    }

    void VulkanComputeCommandList::BeginEvent( const char* eventName )
    {
    }

    void VulkanComputeCommandList::EndEvent()
    {
    }

    void VulkanComputeCommandList::Commit()
    {
        if ( m_impl.HasCommands() == false )
        {
            return;
        }

        m_impl.Close();

        VkCommandBufferSubmitInfo commandBufferSubmitInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
            .commandBuffer = m_impl.GetBuffer(),
            .deviceMask = 0,
        };

        VkSubmitInfo2 submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .commandBufferInfoCount = 1,
            .pCommandBufferInfos = &commandBufferSubmitInfo
        };

        VkResult result = vkQueueSubmit2( m_impl.GetCommandQueue(), 1, &submitInfo, m_impl.GetFence() );
        assert( result == VK_SUCCESS );

        OnCommited();
    }

    void VulkanComputeCommandList::CopyResource( Texture* dest, Texture* src, bool bAsync )
    {
        m_impl.CopyResource( dest, src, bAsync );
    }

    void VulkanComputeCommandList::CopyResource( Buffer* dest, Buffer* src, bool bAsync, uint32 numByte )
    {
        m_impl.CopyResource( dest, src, bAsync, numByte );
    }

    void VulkanComputeCommandList::UpdateSubresource( Texture* dest, const std::span<const uint8>& src, uint32 srcRowSize, bool bAsync, const CubeArea<uint32>* destArea, uint32 subresource )
    {
        m_impl.UpdateSubresource( dest, src, srcRowSize, bAsync, destArea, subresource );
    }

    void VulkanComputeCommandList::UpdateSubresource( Buffer* dest, const std::span<const uint8>& src, bool bAsync, uint32 destOffset, uint32 numByte )
    {
        m_impl.UpdateSubresource( dest, src, bAsync, destOffset, numByte );
    }

    void VulkanComputeCommandList::BindPipelineState( const ComputePipelineState* pipelineState )
    {
        m_impl.BindComputePipelineState( pipelineState );
    }

    void VulkanComputeCommandList::BindShaderResources( const ShaderBindings& shaderBindings )
    {
        m_impl.BindShaderResources( shaderBindings );
    }

    void VulkanComputeCommandList::SetShaderValue( const ShaderParameter& parameter, const void* value )
    {
        m_impl.SetShaderValue( parameter, value );
    }

    void VulkanComputeCommandList::Dispatch( uint32 x, uint32 y, uint32 z )
    {
        m_impl.Dispatch( x, y, z );
    }

    void VulkanComputeCommandList::DispatchRays( const RaytracingPipelineState* pipelineState, const ShaderBindings& shaderBindings, uint32 width, uint32 height, uint32 depth )
    {
    }

    void VulkanComputeCommandList::ExecuteIndirect( IndirectCommandType type, Buffer* argument, uint64 argumentOffset )
    {
    }

    void VulkanComputeCommandList::Initialize()
    {
        m_impl.Initialize();
    }

    void VulkanComputeCommandList::OnCommited()
    {
        m_impl.OnCommited();
    }

    void VulkanCommandList::Prepare()
    {
        m_impl.Prepare();
    }

    void VulkanCommandList::AddTransition( const ResourceTransition& transition )
    {
        m_impl.AddTransition( transition );
    }

    void VulkanCommandList::AddUavBarrier( const UavBarrier& uavBarrier )
    {
        m_impl.AddUavBarrier( uavBarrier );
    }

    void VulkanCommandList::BeginQuery( void* rawQuery )
    {
    }

    void VulkanCommandList::EndQuery( void* rawQuery )
    {
    }

    void VulkanCommandList::BeginEvent( const char* eventName )
    {
    }

    void VulkanCommandList::EndEvent()
    {
    }

    void VulkanCommandList::Commit()
    {
        if ( m_impl.HasCommands() == false )
        {
            return;
        }

        m_impl.Close();

        RenderFrameArray<VkSemaphoreSubmitInfo> waitInfo;
        for ( VkSemaphore waitSemaphore : m_waitSemaphores )
        {
            waitInfo.emplace_back( VkSemaphoreSubmitInfo{
                .sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
                .semaphore = waitSemaphore,
                .stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                .deviceIndex = 0,
            } );
        }

        VkCommandBufferSubmitInfo commandBufferSubmitInfo = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,
            .commandBuffer = m_impl.GetBuffer(),
            .deviceMask = 0,
        };

        VkSubmitInfo2 submitInfo = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2,
            .waitSemaphoreInfoCount = static_cast<uint32>( waitInfo.size() ),
            .pWaitSemaphoreInfos = waitInfo.data(),
            .commandBufferInfoCount = 1,
            .pCommandBufferInfos = &commandBufferSubmitInfo
        };

        VkResult result = vkQueueSubmit2( m_impl.GetCommandQueue(), 1, &submitInfo, m_impl.GetFence() );
        assert( result == VK_SUCCESS );

        m_waitSemaphores.clear();

        OnCommited();
    }

    void VulkanCommandList::CopyResource( Texture* dest, Texture* src, bool bAsync )
    {
        m_impl.CopyResource( dest, src, bAsync );
    }

    void VulkanCommandList::CopyResource( Buffer* dest, Buffer* src, bool bAsync, uint32 numByte )
    {
        m_impl.CopyResource( dest, src, bAsync, numByte );
    }

    void VulkanCommandList::UpdateSubresource( Texture* dest, const std::span<const uint8>& src, uint32 srcRowSize, bool bAsync, const CubeArea<uint32>* destArea, uint32 subresource )
    {
        m_impl.UpdateSubresource( dest, src, srcRowSize, bAsync, destArea, subresource );
    }

    void VulkanCommandList::UpdateSubresource( Buffer* dest, const std::span<const uint8>& src, bool bAsync, uint32 destOffset, uint32 numByte )
    {
        m_impl.UpdateSubresource( dest, src, bAsync, destOffset, numByte );
    }

    void VulkanCommandList::BindPipelineState( const ComputePipelineState* pipelineState )
    {
        m_impl.BindComputePipelineState( pipelineState );
    }

    void VulkanCommandList::BindShaderResources( const ShaderBindings& shaderBindings )
    {
        m_impl.BindShaderResources( shaderBindings );
    }

    void VulkanCommandList::SetShaderValue( const ShaderParameter& parameter, const void* value )
    {
        m_impl.SetShaderValue( parameter, value );
    }

    void VulkanCommandList::Dispatch( uint32 x, uint32 y, uint32 z )
    {
        m_impl.Dispatch( x, y, z );
    }

    void VulkanCommandList::DispatchRays( const RaytracingPipelineState* pipelineState, const ShaderBindings& shaderBindings, uint32 width, uint32 height, uint32 depth )
    {
    }

    void VulkanCommandList::ExecuteIndirect( IndirectCommandType type, Buffer* argument, uint64 argumentOffset )
    {
    }

    void VulkanCommandList::DrawInstanced( uint32 vertexCount, uint32 numInstance, uint32 baseVertexLocation )
    {
        m_impl.DrawInstanced( vertexCount, numInstance, baseVertexLocation );
    }

    void VulkanCommandList::DrawIndexedInstanced( uint32 indexCount, uint32 numInstance, uint32 startIndexLocation, uint32 baseVertexLocation )
    {
        m_impl.DrawIndexedInstanced( indexCount, numInstance, startIndexLocation, baseVertexLocation );
    }

    void VulkanCommandList::DispatchMesh( uint32 x, uint32 y, uint32 z )
    {
        m_impl.DispatchMesh( x, y, z );
    }

    void VulkanCommandList::SetViewports( uint32 count, const CubeArea<float>* areas )
    {
        m_impl.SetViewports( count, areas );
    }

    void VulkanCommandList::SetScissorRects( uint32 count, const RectangleArea<int32>* areas )
    {
        m_impl.SetScissorRects( count, areas );
    }

    void VulkanCommandList::BindVertexBuffer( Buffer* const* vertexBuffers, uint32 startSlot, uint32 numBuffers, const uint32* strides, const uint32* pOffsets )
    {
        m_impl.BindVertexBuffer( vertexBuffers, startSlot, numBuffers, strides, pOffsets );
    }

    void VulkanCommandList::BindIndexBuffer( Buffer* indexBuffer, uint32 indexOffset )
    {
        m_impl.BindIndexBuffer( indexBuffer, indexOffset );
    }

    void VulkanCommandList::BindPipelineState( const GraphicsPipelineState* pipelineState )
    {
        m_impl.BindGraphicsPipelineState( pipelineState );
    }

    void VulkanCommandList::BindRenderTargets( RenderTargetView** pRenderTargets, uint32 renderTargetCount, DepthStencilView* depthStencil )
    {
    }

    void VulkanCommandList::ClearRenderTarget( RenderTargetView* renderTarget )
    {
        m_impl.ClearRenderTarget( renderTarget );
    }

    void VulkanCommandList::ClearDepthStencil( DepthStencilView* depthStencil )
    {
    }

    void VulkanCommandList::BeginRenderPass( const RasterOutputAttachments& attachments )
    {
        m_impl.BeginRenderPass( attachments );
    }

    void VulkanCommandList::EndRenderPass()
    {
        m_impl.EndRenderPass();
    }

    bool VulkanCommandList::CaptureTexture( Texture* texture, DirectX::ScratchImage& outResult )
    {
        return false;
    }

    void VulkanCommandList::AddSubmitWaitSemaphore( VkSemaphore waitSemaphore )
    {
        m_waitSemaphores.emplace_back( waitSemaphore );
    }

    void VulkanCommandList::Initialize()
    {
        m_impl.Initialize();
    }

    void VulkanCommandList::OnCommited()
    {
        m_impl.OnCommited();
    }
}
