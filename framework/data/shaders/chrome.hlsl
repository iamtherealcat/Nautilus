// The shell in chrome. tex0: r = shape, g = height (blurred inside), p0: seconds, opacity of the glow, size of a texel
float3 room(float3 n, float t) {                    // what the metal reflects: a dark hall with two bands of light that wander
    float a = atan2(n.y, n.x) + t * .5, h = n.z;
    float band = smoothstep(.55, 1, sin(a * 2 + 1.1)) * .75 + smoothstep(.75, 1, sin(a * 3 - 2.3 + t * .3)) * .5;
    float base = lerp(.30, .86, smoothstep(-.55, .75, -n.y + .35 * h));
    return base + band * float3(.96, .98, 1.04) * (1 - h * .55);
}
float4 effect(Px i) {
    float2 uv = i.uv, e = float2(p[0].z, 0);
    float shape = tex0.Sample(linearClamp, uv).r;
    float2 g = float2(tex0.Sample(linearClamp, uv + e.xy).g - tex0.Sample(linearClamp, uv - e.xy).g, tex0.Sample(linearClamp, uv + e.yx).g - tex0.Sample(linearClamp, uv - e.yx).g);
    float3 n = normalize(float3(-g * 3.2, .55));
    float sweep = exp(-pow((uv.x + uv.y * .45 - frac(p[0].x * .33) * 2.4 + .4) / .09, 2));
    float3 c = room(n, p[0].x) * .92 + sweep * .55;
    c = 1 - exp(-c * 1.9);
    float glow = tex0.Sample(linearClamp, uv).b * p[0].y;
    float4 o = float4(c, 1) * shape;
    return o + float4(.80, .82, .95, .0) * glow * .30 * (1 - shape) + float4(0, 0, 0, glow * .12) * (1 - shape);
}
