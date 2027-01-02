import builtin;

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
	return float4(input.normal + 1.0f, 1.0f);
}
