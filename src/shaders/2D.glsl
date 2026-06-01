// -------------------------------------------- //
// (c) MahBase 2025 - 2026                      //
// https://mahbase.by/                          //
//                                              //
// Проект Busya Engine.                         //
// Лицензия BSD 2-Clause                        //
//                                              //
// Вклад в этот исходный файл внесли:           //
// Кит [im@mahbase.by], (c) 2025, 2026          //
// -------------------------------------------- //

// 2D поворот фигуры
mat2 Rotate2D(float Angle)
{
  float c = cos(Angle), s = sin(Angle);
  return mat2(c, s, -s, c);
}

// Бесконечная линия
float DrawInfiniteLine(vec2 P, vec2 A, vec2 B, float r)
{
  vec2 g = B - A;
  float d = abs(dot(normalize(vec2(g.y, -g.x)), P - A));
  return smoothstep(r, 0.5*r, d);
}

// Линия с концами
float DrawSegmentLine(vec2 P, vec2 A, vec2 B, float r)
{
  vec2 g = B - A;
  vec2 h = P - A;
  float d = length(h - g * clamp(dot(g, h) / dot(g,g), 0.0, 1.0));
  return smoothstep(r, 0.5*r, d);
}

// Прямоугольник
float DrawRectangle(vec2 pos, vec2 size, vec2 uv)
{
  return (step(pos.x, uv.x) - step(pos.x + size.x,uv.x)) * (step(pos.y - size.y,uv.y) - 
          step(pos.y, uv.y));
}

// Скруглённый по краям прямоугольник
float DrawRoundedRectangle(vec2 pos, vec2 size, float radius, float thickness, vec2 uv)
{
  float d = length(max(abs(uv - pos),size) - size) - radius;
  return smoothstep(0.66, 0.33, d / thickness * 5.0);
}

// Колечко
float DrawRing(vec2 pos, float radius, float thick, vec2 uv)
{
  return mix(1.0, 0.0, smoothstep(thick, thick + 0.01, abs(length(uv-pos) - radius)));
}

// Полигон (Больше краёв = круглее)
float DrawPolygon(vec2 pos, float n, float radius)
{
    const float      PI = 3.14159265359;
    const float  TWO_PI = 6.28318530718;
    vec2 p = pos;
    float angle = atan(p.x, p.y) + PI;
    float r = TWO_PI / n;
    float d = cos(floor(0.5 + angle / r) * r - angle) * length(p) / radius;
    return smoothstep(0.41,0.4,d);
}
