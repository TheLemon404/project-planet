struct VSInput {
	[[vk::location(0)]] float3 position : POSITION;
	[[vk::location(1)]] float4 color : COLOR;
};

struct VSOutput {
	float4 clipPosition : SV_Position;
	float4 color : COLOR;
};

struct Nested {
    float value;
};

struct UniformTest {
    int integer;
    float floater;
    Nested nested;
};

[[vk::binding(0, 1)]]
ConstantBuffer<UniformTest> uniformTest;
[[vk::binding(1, 1)]]
ConstantBuffer<UniformTest> uniformTest2;

[shader("vertex")]
VSOutput vertexMain(VSInput input) {
	VSOutput output;
	output.clipPosition = float4(input.position, 1.0f);
	output.color = input.color + uniformTest.floater + uniformTest2.nested.value;
	return output;
}

[shader("fragment")]
float4 fragmentMain(VSOutput input) {
	return input.color;
}
