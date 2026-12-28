// A piece of the tone bar: white over the colour to black. p0: colour, p1: where the piece begins and ends on the bar, place of the pure colour
float4 effect(Px i) {
    float v = lerp(p[1].x, p[1].y, saturate(i.uv.y));
    float3 c = v < p[1].z ? lerp(float3(.955, .95, .97), p[0].rgb, smoothstep(0, 1, v / p[1].z) * .35 + .65 * v / p[1].z)
                          : lerp(p[0].rgb, float3(.07, .065, .085), pow(saturate((v - p[1].z) / (1 - p[1].z)), 1.25));
    return float4(c, 1) * saturate(.5 - corner(i.at, box.zw, look.x));
}
