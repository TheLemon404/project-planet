import transform;

struct VSInput {
	[[vk::location(0)]] float3 position : POSITION;
    [[vk::location(1)]] float4 color : COLOR;
    [[vk::location(2)]] float3 normal : NORMAL;
	[[vk::location(3)]] float2 uv : UV;
};

struct VSOutput {
	float4 clipPosition : SV_Position;
    float4 color : COLOR;
    float3 normal : NORMAL;
    float2 uv : UV;
};

[shader("vertex")]
VSOutput vertexMain(VSInput input) {
    VSOutput output;
    float4 worldPos = mul(transformData.transform, float4(input.position, 1.0f));
	float4 viewPos = mul(transformData.view, worldPos);
	float4 projPos = mul(transformData.projection, viewPos);
	output.clipPosition = projPos;
    output.color = input.color;
    output.normal = input.normal;
	output.uv = input.uv;
	return output;
}

[shader("fragment")]
float4 fragmentMain(VSOutput input) {
	return float4(input.normal, 1.0f);
}
