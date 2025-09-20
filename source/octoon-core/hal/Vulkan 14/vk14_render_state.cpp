#include "vk14_render_state.h"
#include "vk14_device.h"
#include <iostream>

namespace octoon
{
	namespace hal
	{
		OctoonImplementSubClass(VK14RenderState, RenderState, "VK14RenderState")

		VK14RenderState::VK14RenderState() noexcept
		{
		}

		VK14RenderState::~VK14RenderState() noexcept
		{
			this->close();
		}

		bool
		VK14RenderState::setup(const RenderStateDesc& desc) noexcept
		{
			_desc = desc;

			// 配置光栅化状态
			_rasterizationState = {};
			_rasterizationState.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
			_rasterizationState.depthClampEnable = _desc.getDepthClampEnable() ? VK_TRUE : VK_FALSE;
			_rasterizationState.rasterizerDiscardEnable = _desc.getRasterizerDiscardEnable() ? VK_TRUE : VK_FALSE;
			_rasterizationState.lineWidth = _desc.getLineWidth();

			// 设置多边形模式
			switch (_desc.getPolygonMode())
			{
			case PolygonMode::Point:
				_rasterizationState.polygonMode = VK_POLYGON_MODE_POINT;
				break;
			case PolygonMode::Wireframe:
				_rasterizationState.polygonMode = VK_POLYGON_MODE_LINE;
				break;
			case PolygonMode::Solid:
			default:
				_rasterizationState.polygonMode = VK_POLYGON_MODE_FILL;
				break;
			}

			// 设置剔除模式
			switch (_desc.getCullMode())
			{
			case CullMode::Off:
				_rasterizationState.cullMode = VK_CULL_MODE_NONE;
				break;
			case CullMode::Front:
				_rasterizationState.cullMode = VK_CULL_MODE_FRONT_BIT;
				break;
			case CullMode::Back:
			default:
				_rasterizationState.cullMode = VK_CULL_MODE_BACK_BIT;
				break;
			}

			// 设置正面朝向
			switch (_desc.getFrontFace())
			{
			case FrontFace::CW:
				_rasterizationState.frontFace = VK_FRONT_FACE_CLOCKWISE;
				break;
			case FrontFace::CCW:
			default:
				_rasterizationState.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
				break;
			}

			_rasterizationState.depthBiasEnable = _desc.getDepthBiasEnable() ? VK_TRUE : VK_FALSE;
			_rasterizationState.depthBiasConstantFactor = _desc.getDepthBias();
			_rasterizationState.depthBiasSlopeFactor = _desc.getDepthSlopeScaleBias();

			// 配置颜色混合状态
			_colorBlendAttachment = {};
			_colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
			_colorBlendAttachment.blendEnable = _desc.getBlendEnable() ? VK_TRUE : VK_FALSE;

			if (_desc.getBlendEnable())
			{
				// 设置混合因子
				auto convertBlendFactor = [](BlendMode mode) -> VkBlendFactor {
					switch (mode)
					{
					case BlendMode::Zero: return VK_BLEND_FACTOR_ZERO;
					case BlendMode::One: return VK_BLEND_FACTOR_ONE;
					case BlendMode::SrcColor: return VK_BLEND_FACTOR_SRC_COLOR;
					case BlendMode::OneMinusSrcCol: return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
					case BlendMode::SrcAlpha: return VK_BLEND_FACTOR_SRC_ALPHA;
					case BlendMode::OneMinusSrcAlpha: return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
					case BlendMode::DstCol: return VK_BLEND_FACTOR_DST_COLOR;
					case BlendMode::OneMinusDstCol: return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
					case BlendMode::DstAlpha: return VK_BLEND_FACTOR_DST_ALPHA;
					case BlendMode::OneMinusDstAlpha: return VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
					default: return VK_BLEND_FACTOR_ONE;
					}
				};

				auto convertBlendOp = [](BlendOp op) -> VkBlendOp {
					switch (op)
					{
					case BlendOp::Add: return VK_BLEND_OP_ADD;
					case BlendOp::Subtract: return VK_BLEND_OP_SUBTRACT;
					case BlendOp::RevSubtract: return VK_BLEND_OP_REVERSE_SUBTRACT;
					default: return VK_BLEND_OP_ADD;
					}
				};

				_colorBlendAttachment.srcColorBlendFactor = convertBlendFactor(_desc.getBlendSrc());
				_colorBlendAttachment.dstColorBlendFactor = convertBlendFactor(_desc.getBlendDest());
				_colorBlendAttachment.colorBlendOp = convertBlendOp(_desc.getBlendOp());
				_colorBlendAttachment.srcAlphaBlendFactor = convertBlendFactor(_desc.getBlendAlphaSrc());
				_colorBlendAttachment.dstAlphaBlendFactor = convertBlendFactor(_desc.getBlendAlphaDest());
				_colorBlendAttachment.alphaBlendOp = convertBlendOp(_desc.getBlendAlphaOp());
			}

			_colorBlendState = {};
			_colorBlendState.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
			_colorBlendState.logicOpEnable = VK_FALSE;
			_colorBlendState.logicOp = VK_LOGIC_OP_COPY;
			_colorBlendState.attachmentCount = 1;
			_colorBlendState.pAttachments = &_colorBlendAttachment;

			// 配置深度模板状态
			_depthStencilState = {};
			_depthStencilState.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
			_depthStencilState.depthTestEnable = _desc.getDepthEnable() ? VK_TRUE : VK_FALSE;
			_depthStencilState.depthWriteEnable = _desc.getDepthWriteEnable() ? VK_TRUE : VK_FALSE;
			_depthStencilState.stencilTestEnable = _desc.getStencilEnable() ? VK_TRUE : VK_FALSE;
			_depthStencilState.depthBoundsTestEnable = _desc.getDepthBoundsEnable() ? VK_TRUE : VK_FALSE;
			_depthStencilState.minDepthBounds = _desc.getDepthMin();
			_depthStencilState.maxDepthBounds = _desc.getDepthMax();

			// 设置深度比较函数
			auto convertCompareOp = [](CompareFunction func) -> VkCompareOp {
				switch (func)
				{
				case CompareFunction::Never: return VK_COMPARE_OP_NEVER;
				case CompareFunction::Less: return VK_COMPARE_OP_LESS;
				case CompareFunction::Equal: return VK_COMPARE_OP_EQUAL;
				case CompareFunction::Lequal: return VK_COMPARE_OP_LESS_OR_EQUAL;
				case CompareFunction::Greater: return VK_COMPARE_OP_GREATER;
				case CompareFunction::NotEqual: return VK_COMPARE_OP_NOT_EQUAL;
				case CompareFunction::Gequal: return VK_COMPARE_OP_GREATER_OR_EQUAL;
				case CompareFunction::Always: return VK_COMPARE_OP_ALWAYS;
				default: return VK_COMPARE_OP_LESS;
				}
			};

			_depthStencilState.depthCompareOp = convertCompareOp(_desc.getDepthFunc());

			// 配置多重采样状态
			_multisampleState = {};
			_multisampleState.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
			_multisampleState.sampleShadingEnable = VK_FALSE;
			_multisampleState.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT; // 默认无多重采样

			return true;
		}

		void
		VK14RenderState::close() noexcept
		{
		}

		const RenderStateDesc&
		VK14RenderState::getStateDesc() const noexcept
		{
			return _desc;
		}

		VkPipelineRasterizationStateCreateInfo
		VK14RenderState::getRasterizationState() const noexcept
		{
			return _rasterizationState;
		}

		VkPipelineColorBlendStateCreateInfo
		VK14RenderState::getColorBlendState() const noexcept
		{
			return _colorBlendState;
		}

		VkPipelineDepthStencilStateCreateInfo
		VK14RenderState::getDepthStencilState() const noexcept
		{
			return _depthStencilState;
		}

		VkPipelineMultisampleStateCreateInfo
		VK14RenderState::getMultisampleState() const noexcept
		{
			return _multisampleState;
		}

		void
		VK14RenderState::setDevice(const GraphicsDevicePtr& device) noexcept
		{
			_device = device;
		}

		GraphicsDevicePtr
		VK14RenderState::getDevice() const noexcept
		{
			return _device.lock();
		}

		const VkPipelineColorBlendAttachmentState&
		VK14RenderState::getColorBlendAttachment() const noexcept
		{
			return _colorBlendAttachment;
		}
	}
}