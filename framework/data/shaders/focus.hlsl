// What does not belong to the open picker steps back: blurred and darker, but for one card.
// p0: tint, p1: the card (left, top, right, bottom in the rectangle), p2: its radius, how far
float4 effect(Px i) {
    float4 b = backdrop.Sample(linearClamp, i.pos.xy * screen.zw);
    float3 c = lerp(b.rgb, p[0].rgb, p[0].a);
    float hole = saturate(.5 - corner(i.at - p[1].xy, p[1].zw - p[1].xy, p[2].x));
    float cover = saturate(.5 - corner(i.at, box.zw, look.x)) * (1 - hole) * p[2].y;
    return float4(c, 1) * cover;
}
