#pragma once

#include <vector>

namespace agl
{
    class VulkanPipelineLayout final : public BindingLayoutObject
    {
    public:
        VkDescriptorSetLayout GetDescriptorSetLayout() const;
        VkShaderStageFlags GetStageFlags() const;
        VkPipelineLayout GetLayout() const;
        const std::vector<VkDescriptorPoolSize>& GetRequiredDescriptorCounts() const;

        explicit VulkanPipelineLayout( const GraphicsPipelineStateDesc& desc );
        explicit VulkanPipelineLayout( const ComputePipelineStateDesc& desc );

    private:
        virtual void InitResource() override;
        virtual void FreeResource() override;

        void InitializeSRV( ShaderType shaderType, const ShaderParameterInfo& paramInfo );
        void InitializeUAV( ShaderType shaderType, const ShaderParameterInfo& paramInfo );
        void InitializeCB( ShaderType shaderType, const ShaderParameterInfo& paramInfo );
        void InitializeSampler( ShaderType shaderType, const ShaderParameterInfo& paramInfo );

        void CalcRequiredDescriptorCounts();

        using ShaderParameterInfoArray = std::vector<std::pair<ShaderType, const ShaderParameterInfo*>, InlineAllocator<std::pair<ShaderType, const ShaderParameterInfo*>, NumNonRTShaderTypes<uint32>>>;

        VkDescriptorSetLayout m_descriptorSetLayout = VK_NULL_HANDLE;
        VkShaderStageFlags m_stageFlags = 0;
        VkPipelineLayout m_layout = VK_NULL_HANDLE;

        std::vector<VkDescriptorSetLayoutBinding> m_descriptorSetLayoutBindings;
        std::vector<VkDescriptorPoolSize> m_requiredDescriptorCounts;
    };
}
