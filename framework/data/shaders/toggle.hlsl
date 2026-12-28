// A switch: on the side opposite of the knob the colour breaks up into dots, first holes, then single dots.
// p0: colour, p1: knob, p2: place of the knob 0 to 1, how far the pattern has grown, ring around the knob, pixels per unit
float4 effect(Px i) {
    float k = p[2].w, t = p[2].x;
    float2 u = i.at / k;
    float side = t > .5 ? u.x : 48 - u.x;
    float fill = lerp(1, .30 + .70 * saturate(side / 21.5), p[2].y);
    const float pitch = 4.1;
    float wave = .5 - .25 * (cos(side * 6.28318 / pitch) + cos((u.y - 14) * 6.28318 / pitch));
    float dots = saturate((wave - (1 - fill)) / (.55 / k) + .5);
    if (fill > .985) dots = 1;
    float shape = saturate(.5 - corner(i.at, box.zw, look.x)) * dots;
    float squeeze = 1 - abs(2 * t - 1);
    float2 r = float2(12.2 + 2.6 * squeeze, 12.2 - .7 * squeeze) - p[2].z * 1.1;
    float2 q = (u - float2(lerp(12.7, 35.3, t), 14)) / r;
    float len = length(q), knob = saturate(.5 - (len - 1) * min(r.x, r.y) * k);
    float4 c = float4(p[0].rgb, 1) * (p[0].a * shape);
    c = c * (1 - knob * p[1].a) + float4(p[1].rgb, 1) * (knob * p[1].a);
    return c;
}
