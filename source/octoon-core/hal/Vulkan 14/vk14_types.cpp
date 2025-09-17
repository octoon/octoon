#include "vk14_types.h"

namespace octoon
{
	namespace hal
	{
		VkFormat VK14Types::asVertexFormat(UniformAttributeFormat format) noexcept
		{
			switch (format)
			{
			case UniformAttributeFormat::Float:     return VK_FORMAT_R32_SFLOAT;
			case UniformAttributeFormat::Float2:    return VK_FORMAT_R32G32_SFLOAT;
			case UniformAttributeFormat::Float3:    return VK_FORMAT_R32G32B32_SFLOAT;
			case UniformAttributeFormat::Float4:    return VK_FORMAT_R32G32B32A32_SFLOAT;
			case UniformAttributeFormat::Int:       return VK_FORMAT_R32_SINT;
			case UniformAttributeFormat::Int2:      return VK_FORMAT_R32G32_SINT;
			case UniformAttributeFormat::Int3:      return VK_FORMAT_R32G32B32_SINT;
			case UniformAttributeFormat::Int4:      return VK_FORMAT_R32G32B32A32_SINT;
			case UniformAttributeFormat::UInt:      return VK_FORMAT_R32_UINT;
			case UniformAttributeFormat::UInt2:     return VK_FORMAT_R32G32_UINT;
			case UniformAttributeFormat::UInt3:     return VK_FORMAT_R32G32B32_UINT;
			case UniformAttributeFormat::UInt4:     return VK_FORMAT_R32G32B32A32_UINT;
			default:                                 return VK_FORMAT_UNDEFINED;
			}
		}

		VkFormat VK14Types::asIndexFormat(IndexFormat format) noexcept
		{
			switch (format)
			{
			case IndexFormat::UInt16: return VK_FORMAT_R16_UINT;
			case IndexFormat::UInt32: return VK_FORMAT_R32_UINT;
			default:                  return VK_FORMAT_UNDEFINED;
			}
		}

		VkFormat VK14Types::asTextureFormat(GraphicsFormat format) noexcept
		{
			switch (format)
			{
			case GraphicsFormat::R8UNorm:          return VK_FORMAT_R8_UNORM;
			case GraphicsFormat::R8G8UNorm:        return VK_FORMAT_R8G8_UNORM;
			case GraphicsFormat::R8G8B8UNorm:      return VK_FORMAT_R8G8B8_UNORM;
			case GraphicsFormat::R8G8B8A8UNorm:    return VK_FORMAT_R8G8B8A8_UNORM;
			case GraphicsFormat::R16UNorm:         return VK_FORMAT_R16_UNORM;
			case GraphicsFormat::R16G16UNorm:      return VK_FORMAT_R16G16_UNORM;
			case GraphicsFormat::R16G16B16UNorm:   return VK_FORMAT_R16G16B16_UNORM;
			case GraphicsFormat::R16G16B16A16UNorm: return VK_FORMAT_R16G16B16A16_UNORM;
			case GraphicsFormat::R32SFloat:        return VK_FORMAT_R32_SFLOAT;
			case GraphicsFormat::R32G32SFloat:     return VK_FORMAT_R32G32_SFLOAT;
			case GraphicsFormat::R32G32B32SFloat:  return VK_FORMAT_R32G32B32_SFLOAT;
			case GraphicsFormat::R32G32B32A32SFloat: return VK_FORMAT_R32G32B32A32_SFLOAT;
			case GraphicsFormat::D16UNorm:         return VK_FORMAT_D16_UNORM;
			case GraphicsFormat::D24UNorm_S8UInt:  return VK_FORMAT_D24_UNORM_S8_UINT;
			case GraphicsFormat::D32_SFLOAT:       return VK_FORMAT_D32_SFLOAT;
			case GraphicsFormat::D32_SFLOAT_S8UInt: return VK_FORMAT_D32_SFLOAT_S8_UINT;
			default:                               return VK_FORMAT_UNDEFINED;
			}
		}

		VkCompareOp VK14Types::asCompareOp(CompareFunction func) noexcept
		{
			switch (func)
			{
			case CompareFunction::Never:        return VK_COMPARE_OP_NEVER;
			case CompareFunction::Less:         return VK_COMPARE_OP_LESS;
			case CompareFunction::Equal:        return VK_COMPARE_OP_EQUAL;
			case CompareFunction::Lequal:   return VK_COMPARE_OP_LESS_OR_EQUAL;
			case CompareFunction::Greater:      return VK_COMPARE_OP_GREATER;
			case CompareFunction::NotEqual:     return VK_COMPARE_OP_NOT_EQUAL;
			case CompareFunction::Gequal:   return VK_COMPARE_OP_GREATER_OR_EQUAL;
			case CompareFunction::Always:       return VK_COMPARE_OP_ALWAYS;
			default:                           return VK_COMPARE_OP_NEVER;
			}
		}

		VkCullModeFlags VK14Types::asCullMode(CullMode mode) noexcept
		{
			switch (mode)
			{
			case CullMode::Off:       return VK_CULL_MODE_NONE;
			case CullMode::Front:     return VK_CULL_MODE_FRONT_BIT;
			case CullMode::Back:      return VK_CULL_MODE_BACK_BIT;
			case CullMode::FrontBack: return VK_CULL_MODE_FRONT_AND_BACK;
			default:                  return VK_CULL_MODE_NONE;
			}
		}

		VkPrimitiveTopology VK14Types::asPrimitiveTopology(VertexType type) noexcept
		{
			switch (type)
			{
			case VertexType::PointList:     return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
			case VertexType::LineList:      return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
			case VertexType::LineStrip:     return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
			case VertexType::TriangleList:  return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
			case VertexType::TriangleStrip: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
			case VertexType::TriangleFan:   return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
			default:                        return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
			}
		}

		VkBlendFactor VK14Types::asBlendFactor(BlendMode factor) noexcept
		{
			switch (factor)
			{
			case BlendMode::Zero:                return VK_BLEND_FACTOR_ZERO;
			case BlendMode::One:                 return VK_BLEND_FACTOR_ONE;
			case BlendMode::SrcColor:            return VK_BLEND_FACTOR_SRC_COLOR;
			case BlendMode::OneMinusSrcCol:      return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
			case BlendMode::DstCol:              return VK_BLEND_FACTOR_DST_COLOR;
			case BlendMode::OneMinusDstCol:      return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
			case BlendMode::SrcAlpha:            return VK_BLEND_FACTOR_SRC_ALPHA;
			case BlendMode::OneMinusSrcAlpha:    return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
			case BlendMode::DstAlpha:            return VK_BLEND_FACTOR_DST_ALPHA;
			case BlendMode::OneMinusDstAlpha:    return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
			case BlendMode::ConstantColor:       return VK_BLEND_FACTOR_CONSTANT_COLOR;
			case BlendMode::OneMinusConstantColor: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
			case BlendMode::ConstantAlpha:       return VK_BLEND_FACTOR_CONSTANT_ALPHA;
			case BlendMode::OneMinusConstantAlpha: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_ALPHA;
			case BlendMode::SrcAlphaSaturate:    return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
			default:                            return VK_BLEND_FACTOR_ONE;
			}
		}

		VkFilter VK14Types::asFilter(SamplerFilter filter) noexcept
		{
			switch (filter)
			{
			case SamplerFilter::Nearest: return VK_FILTER_NEAREST;
			case SamplerFilter::Linear:  return VK_FILTER_LINEAR;
			default:                    return VK_FILTER_LINEAR;
			}
		}

		VkSamplerAddressMode VK14Types::asAddressMode(SamplerWrap wrap) noexcept
		{
			switch (wrap)
			{
			case SamplerWrap::Repeat:         return VK_SAMPLER_ADDRESS_MODE_REPEAT;
			case SamplerWrap::Mirror:      return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
			case SamplerWrap::ClampToEdge:    return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
			default:                         return VK_SAMPLER_ADDRESS_MODE_REPEAT;
			}
		}

		VkShaderStageFlagBits VK14Types::asShaderStage(ShaderStageFlags stage) noexcept
		{
			switch (stage)
			{
			case ShaderStageFlagBits::VertexBit:           return VK_SHADER_STAGE_VERTEX_BIT;
			case ShaderStageFlagBits::FragmentBit:         return VK_SHADER_STAGE_FRAGMENT_BIT;
			case ShaderStageFlagBits::GeometryBit:         return VK_SHADER_STAGE_GEOMETRY_BIT;
			case ShaderStageFlagBits::ComputeBit:          return VK_SHADER_STAGE_COMPUTE_BIT;
			case ShaderStageFlagBits::TessControlBit:      return VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
			case ShaderStageFlagBits::TessEvaluationBit:   return VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
			default:                                      return VK_SHADER_STAGE_VERTEX_BIT;
			}
		}

		GraphicsFormat VK14Types::asGraphicsFormat(VkFormat format) noexcept
		{
			switch (format)
			{
			case VK_FORMAT_R8_UNORM:           return GraphicsFormat::R8UNorm;
			case VK_FORMAT_R8G8_UNORM:         return GraphicsFormat::R8G8UNorm;
			case VK_FORMAT_R8G8B8_UNORM:       return GraphicsFormat::R8G8B8UNorm;
			case VK_FORMAT_R8G8B8A8_UNORM:     return GraphicsFormat::R8G8B8A8UNorm;
			case VK_FORMAT_R32_SFLOAT:         return GraphicsFormat::R32SFloat;
			case VK_FORMAT_R32G32_SFLOAT:      return GraphicsFormat::R32G32SFloat;
			case VK_FORMAT_R32G32B32_SFLOAT:   return GraphicsFormat::R32G32B32SFloat;
			case VK_FORMAT_R32G32B32A32_SFLOAT: return GraphicsFormat::R32G32B32A32SFloat;
			case VK_FORMAT_D16_UNORM:          return GraphicsFormat::D16UNorm;
			case VK_FORMAT_D24_UNORM_S8_UINT:  return GraphicsFormat::D24UNorm_S8UInt;
			case VK_FORMAT_D32_SFLOAT:         return GraphicsFormat::D32_SFLOAT;
			case VK_FORMAT_D32_SFLOAT_S8_UINT: return GraphicsFormat::D32_SFLOAT_S8UInt;
			default:                          return GraphicsFormat::Undefined;
			}
		}

		VkImageLayout VK14Types::asImageLayout(GraphicsImageLayout layout) noexcept
		{
			switch (layout)
			{
			case GraphicsImageLayout::Undefined:                    return VK_IMAGE_LAYOUT_UNDEFINED;
			case GraphicsImageLayout::General:                     return VK_IMAGE_LAYOUT_GENERAL;
			case GraphicsImageLayout::ColorAttachmentOptimal:      return VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
			case GraphicsImageLayout::DepthStencilAttachmentOptimal: return VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
			case GraphicsImageLayout::DepthStencilReadOnlyOptimal: return VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
			case GraphicsImageLayout::ShaderReadOnlyOptimal:       return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
			case GraphicsImageLayout::TransferSrcOptimal:          return VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
			case GraphicsImageLayout::TransferDstOptimal:          return VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
			case GraphicsImageLayout::Preinitialized:              return VK_IMAGE_LAYOUT_PREINITIALIZED;
			default:                                               return VK_IMAGE_LAYOUT_UNDEFINED;
			}
		}

		VkSampleCountFlagBits VK14Types::asSampleCount(GraphicsSampleFlags samples) noexcept
		{
			if (samples & GraphicsSampleFlagBits::bit64) return VK_SAMPLE_COUNT_64_BIT;
			if (samples & GraphicsSampleFlagBits::bit32) return VK_SAMPLE_COUNT_32_BIT;
			if (samples & GraphicsSampleFlagBits::bit16) return VK_SAMPLE_COUNT_16_BIT;
			if (samples & GraphicsSampleFlagBits::bit8)  return VK_SAMPLE_COUNT_8_BIT;
			if (samples & GraphicsSampleFlagBits::bit4)  return VK_SAMPLE_COUNT_4_BIT;
			if (samples & GraphicsSampleFlagBits::bit2)  return VK_SAMPLE_COUNT_2_BIT;
			return VK_SAMPLE_COUNT_1_BIT;
		}

		VkPolygonMode VK14Types::asPolygonMode(PolygonMode mode) noexcept
		{
			switch (mode)
			{
			case PolygonMode::Point:     return VK_POLYGON_MODE_POINT;
			case PolygonMode::Wireframe: return VK_POLYGON_MODE_LINE;
			case PolygonMode::Solid:     return VK_POLYGON_MODE_FILL;
			default:                    return VK_POLYGON_MODE_FILL;
			}
		}

		VkFrontFace VK14Types::asFrontFace(FrontFace face) noexcept
		{
			switch (face)
			{
			case FrontFace::CW:  return VK_FRONT_FACE_CLOCKWISE;
			case FrontFace::CCW: return VK_FRONT_FACE_COUNTER_CLOCKWISE;
			default:            return VK_FRONT_FACE_COUNTER_CLOCKWISE;
			}
		}

		VkStencilOp VK14Types::asStencilOp(StencilOp op) noexcept
		{
			switch (op)
			{
			case StencilOp::Keep:    return VK_STENCIL_OP_KEEP;
			case StencilOp::Replace: return VK_STENCIL_OP_REPLACE;
			case StencilOp::Incr:    return VK_STENCIL_OP_INCREMENT_AND_CLAMP;
			case StencilOp::Decr:    return VK_STENCIL_OP_DECREMENT_AND_CLAMP;
			case StencilOp::Zero:    return VK_STENCIL_OP_ZERO;
			default:                return VK_STENCIL_OP_KEEP;
			}
		}

		VkBlendOp VK14Types::asBlendOp(BlendOp op) noexcept
		{
			switch (op)
			{
			case BlendOp::Add:        return VK_BLEND_OP_ADD;
			case BlendOp::Subtract:   return VK_BLEND_OP_SUBTRACT;
			case BlendOp::RevSubtract: return VK_BLEND_OP_REVERSE_SUBTRACT;
			default:                 return VK_BLEND_OP_ADD;
			}
		}

		VkSamplerMipmapMode VK14Types::asMipmapMode(SamplerFilter filter) noexcept
		{
			switch (filter)
			{
			case SamplerFilter::Nearest: return VK_SAMPLER_MIPMAP_MODE_NEAREST;
			case SamplerFilter::Linear:  return VK_SAMPLER_MIPMAP_MODE_LINEAR;
			default:                    return VK_SAMPLER_MIPMAP_MODE_LINEAR;
			}
		}

		VkBufferUsageFlags VK14Types::asBufferUsage(GraphicsUsageFlags usage) noexcept
		{
			VkBufferUsageFlags flags = 0;
			if (usage & GraphicsUsageFlagBits::ReadBit) flags |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
			if (usage & GraphicsUsageFlagBits::WriteBit) flags |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;
			// 默认添加一些常用的缓冲区用途
			flags |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
			return flags;
		}

		VkImageUsageFlags VK14Types::asImageUsage(GraphicsUsageFlags usage) noexcept
		{
			VkImageUsageFlags flags = 0;
			if (usage & GraphicsUsageFlagBits::ReadBit) flags |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
			if (usage & GraphicsUsageFlagBits::WriteBit) flags |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
			// 默认添加一些常用的图像用途
			flags |= VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
			return flags;
		}

		VkMemoryPropertyFlags VK14Types::asMemoryProperty(GraphicsUsageFlags usage) noexcept
		{
			VkMemoryPropertyFlags flags = 0;
			if (usage & GraphicsUsageFlagBits::ReadBit) flags |= VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT;
			if (usage & GraphicsUsageFlagBits::WriteBit) flags |= VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
			if (usage & GraphicsUsageFlagBits::DynamicStorageBit) flags |= VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
			return flags ? flags : VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
		}

		VkDescriptorType VK14Types::asDescriptorType(UniformAttributeFormat type) noexcept
		{
			switch (type)
			{
			case UniformAttributeFormat::Sampler:              return VK_DESCRIPTOR_TYPE_SAMPLER;
			case UniformAttributeFormat::CombinedImageSampler: return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
			case UniformAttributeFormat::SamplerImage:         return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
			case UniformAttributeFormat::StorageImage:         return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
			case UniformAttributeFormat::UniformTexelBuffer:   return VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER;
			case UniformAttributeFormat::StorageTexelBuffer:   return VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER;
			case UniformAttributeFormat::UniformBuffer:        return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			case UniformAttributeFormat::StorageBuffer:        return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
			case UniformAttributeFormat::UniformBufferDynamic: return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
			case UniformAttributeFormat::StorageBufferDynamic: return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC;
			case UniformAttributeFormat::InputAttachment:      return VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT;
			default:                                           return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			}
		}

		GraphicsImageLayout VK14Types::asGraphicsImageLayout(VkImageLayout layout) noexcept
		{
			switch (layout)
			{
			case VK_IMAGE_LAYOUT_UNDEFINED:                        return GraphicsImageLayout::Undefined;
			case VK_IMAGE_LAYOUT_GENERAL:                          return GraphicsImageLayout::General;
			case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL:         return GraphicsImageLayout::ColorAttachmentOptimal;
			case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL: return GraphicsImageLayout::DepthStencilAttachmentOptimal;
			case VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL:  return GraphicsImageLayout::DepthStencilReadOnlyOptimal;
			case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL:         return GraphicsImageLayout::ShaderReadOnlyOptimal;
			case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL:             return GraphicsImageLayout::TransferSrcOptimal;
			case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL:             return GraphicsImageLayout::TransferDstOptimal;
			case VK_IMAGE_LAYOUT_PREINITIALIZED:                   return GraphicsImageLayout::Preinitialized;
			default:                                              return GraphicsImageLayout::Undefined;
			}
		}
	}
}