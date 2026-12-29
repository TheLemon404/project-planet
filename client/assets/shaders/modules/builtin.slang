module builtin;

public struct VSInput {
	[[vk::location(0)]] public float3 position : POSITION;
	[[vk::location(1)]] public float4 color : COLOR;
	[[vk::location(2)]] public float3 normal : NORMAL;
	[[vk::location(3)]] public float2 uv : UV;
};

public struct VSOutput {
	public float4 clipPosition : SV_Position;
	public float4 color : COLOR;
	public float3 normal : NORMAL;
	public float2 uv : UV;
};

public struct TransformData {
    public float4x4 transform;
    public float4x4 view;
    public float4x4 projection;
};

[[vk::binding(0, 1)]]
public ConstantBuffer<TransformData> transformData;
