// The soft grey clouds behind the window in the reference, for comparison pictures. p0.x: seconds
float4 effect(Px i) {
    float2 v = i.pos.xy / screen.y;
    float t = p[0].x * .04;
    float a = noise(v * 1.7 + float2(t, 3)) * .6 + noise(v * 3.1 + float2(5, -t)) * .4;
    float c = lerp(.075, .335, smoothstep(.22, .78, a));
    c *= 1 - .25 * v.y;
    c += (grain(i.pos.xy) - .5) / 255;
    return float4(c.xxx, 1);
}
