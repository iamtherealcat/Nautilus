// The night picture behind a crosshair: a grid under slow violet clouds. p0: accent, p1: height of the picture, seed, light, pixels per unit
float4 effect(Px i) {
    float k = p[1].w;
    float2 u = i.at / k;
    if (u.y > p[1].x) return 0;
    float t = look.z * .05, s = p[1].y;
    float2 v = u / 100;
    float cloud = smoothstep(.30, .74, noise(v * float2(1.15, 1.3) + float2(s * 7.3 + t, s * 3.1 - t * .6)) * .75 + noise(v * 2.3 + float2(-t, s * 5)) * .25);
    float high = exp(-pow(u.y / (p[1].x * .56), 2));
    float3 low = lerp(float3(.118, .112, .192), p[0].rgb * .20, .35), sky = p[0].rgb * .455;
    float3 c = lerp(low, sky, saturate(high * (.10 + 1.05 * cloud)));
    float2 g = abs(frac((u - float2(143.5, 70.5)) / 23.5 + .5) - .5) * 23.5;        // a crossing lies in the middle
    float grid = max(saturate((.5 - g.x) * k + .5), saturate((.5 - g.y) * k + .5));
    c += (p[0].rgb * .5 + .5) * grid * .115;
    float d = length(u - float2(143.5, 70.5));
    c = lerp(c, low * .98, saturate((46 - d) * k + .5) * .94);
    c += (grain(i.pos.xy) - .5) / 255;
    if (p[1].z > .5) c = lerp(c, 1, .08);
    float cover = saturate(.5 - corner(i.at, box.zw, look.x)) * saturate((p[1].x - u.y) * k + .5);
    return float4(c, 1) * cover;
}
