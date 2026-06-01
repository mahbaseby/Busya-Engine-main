// -------------------------------------------- //
// (c) MahBase 2025 - 2026                      //
// https://mahbase.by/                          //
//                                              //
// Проект BitLoom Engine.                       //
// Распространение исходного кода данного       //
// проекта запрещено.                           //
//                                              //
// Вклад в этот исходный файл внесли:           //
// Кит [im@mahbase.by], (c) 2025, 2026          //
// -------------------------------------------- //

#version 450 

// layout (location = 0) out vec2 outUV;

vec2 outUV;

void main() 
{
    outUV = vec2(gl_VertexIndex & 2, (gl_VertexIndex << 1) & 2);
    gl_Position = vec4(outUV * 2.0f + -1.0f, 0.0f, 1.0f);
}
