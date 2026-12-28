module transform;

public struct TransformData {
    public float4x4 transform;
    public float4x4 view;
    public float4x4 projection;
};

[[vk::binding(0, 1)]]
public ConstantBuffer<TransformData> transformData;
