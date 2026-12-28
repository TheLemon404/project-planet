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
	output.clipPosition = mul(float4(input.position, 1.0f), (transformData.transform * transformData.view * transformData.projection));
	output.color = input.color;
	return output;
}

[shader("fragment")]
float4 fragmentMain(VSOutput input) {
	return input.color;
}
