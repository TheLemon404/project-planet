import transform;

struct VSInput {
	[[vk::location(0)]] float3 position : POSITION;
	[[vk::location(1)]] float4 color : COLOR;
};

struct VSOutput {
	float4 clipPosition : SV_Position;
	float4 color : COLOR;
};

[shader("vertex")]
VSOutput vertexMain(VSInput input) {
    VSOutput output;
    float4 worldPos = mul(transformData.transform, float4(input.position, 1.0f));
	float4 viewPos = mul(transformData.view, worldPos);
	float4 projPos = mul(transformData.projection, viewPos);
	output.clipPosition = projPos;
	output.color = input.color;
	return output;
}

[shader("fragment")]
float4 fragmentMain(VSOutput input) {
	return input.color;
}
