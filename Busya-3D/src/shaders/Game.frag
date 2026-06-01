// -------------------------------------------- //
// (c) Студия MahBase 2025 - 2026               //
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

#extension GL_EXT_nonuniform_qualifier : require
#extension GL_EXT_scalar_block_layout  : require

layout(binding = 1, std430) uniform UniformBufferObject
{
    vec3 PlayerPosXYZ;
    float CamRotationX;
    float CamRotationY;
    int WindowWidth;
    int WindowHeight;
    int EngineStatus;
    int Framerate;
    float MenuButtonsPos;
    int MenuWindowMode;
    int ObjectsCount;
    float ObjectMaps[100][21];
} ubo;

layout(set = 0, binding = 2) uniform sampler2D Textures[];
layout(origin_upper_left) in vec4 gl_FragCoord;
layout(location = 0) out vec4 outColor;
layout(location = 1) out vec4 fragColor;

float ObjectNormal[100][3];

#include "Font.glsl"
#include "2D.glsl"

#define MAX_DIST 1000.0

// Сцена
const float Gamma = 2.0; // От гаммы зависит насколько будет яркая картинка

// const int ObjectsCount = 1; // Сколько обьектов на сцене

//Надстройки объектов
//float ObjectMap[ubo.ObjectsCount][21] =
//{
//    {5., 0., 0., 0.,      1., 0., 0.,     0., 0., 0.,     0., 0., 0.,     1.,0.,0., 0., 0., 0.,    2.,     0.25}
//};

//
// ID объектов:
//
// Меньше чем 1 - Ничего
// 2 - Плоскость три вершины (треугольник)
// 3 - Плоскость четыре вершины (квадрат)
// 4 - Коробка (Куб который не одинаков по сторонам)
// 5 - Шар
// 6 - Капсула
// 7 - Конус
// 8 - Закругленная по углам коробка
// 9 - Пончик
// 10 - Склон (Куб с шестью вершинами)
// 11 - Бесконечный пол
// 12 - Цилиндр
// 13 - Эллипсоид
//
//
// ID текстур:
//
// 0 - Ничего
// 1 - Логотип MahBase
// 2 - Земля
// 3 - Снег
// 4 - Песок
// 5 - Листва
// 6 - Дуб
// 7 - Берёза
// 8 - Деревянный материал 1
// 9 - Деревянный материал 2
// 10 - Деревянный материал 3
// 11 - Обои 1 "Цветные пятна"
// 12 - Обои 2 "Небо"
// 13 - Обои 3 "Кубики"
// 14 - Пупырчатая плитка
// 15 - Узор для пола
// 16 - Песчаный камень
// 17 - Булыжник
// 18 - шерсть
// 19 - мусор
// 20 - Желтые и черные полосы (опасность)
// 21 - Кирпичи

/*
 Пример надстроек объектов
    !!!!!!!! (Примечание: Везде где ноль - обязательно должно быть ноль)

const float ObjectMap[ObjectsCount][21] =
{
    -----------
    ничего


    {0,     0., 0., 0.,     0., 0., 0.,     0., 0., 0.,     0., 0., 0.      0.,0.,0., 0.,0.,0.,     0.,     0.},

    -----------

    плоскость три вершины

    ID      Первая вершина  Вторая вершина  Третья вершина                  Цвет (RGB делить                    Текстура    Размер
                                                                            на 255)                                         Текстуры

    {2.,        1., 1., 1.,     3., 6., 1.,     6., 1., 1.,     0., 0., 0.,     ?.,?.,?.,   0.,0.,0.,           1.,         0.25},

    -----------

    плоскость четыре вершины

    ID      Первая вершина  Вторая вершина  Третья вершина      Четвертая вершина   Цвет                        Текстура    Размер текстуры

    {3.,        1., 1., 1.,     1., 10., 1.,    10., 10., 1.,       10., 1., 1.,        ?.,?.,?.,   0.,0.,0.,   1.,         0.25},

    ----------

    куб (коробка)

    ID      Начальная точка     Конец                           Поворот XYZ         Цвет        (Сгенерированная    Текстура
                                                                                                нормаль)                    Размер текстуры

    {4.,        1., 10., 1.,        10., 1., 10.,   0., 0., 0.,     ?., ?., ?.,         ?.,?.,?.,   0.,0.,0.,       1.,     0.25},

    ----------

    шар

    ID      Положение XYZ       Радиус                                                  Цвет                        Текстура Размер текстуры

    {5.,        10., 10., 10.,      1.,     0., 0.,     0., 0., 0.,     ?., ?., ?.,     ?.,?.,?.,   0.,0.,0.,       1.,      0.25},

    ----------

    капсула

    ID      Первая точка        Вторая точка        Радиус                      Цвет                                Текстура    Размер текстуры

    {6.,        1., 1., 1.,         1., 5., 1.,         10., 0., 0.,   0., 0., 0.,  ?.,?.,?., 0.,0.,0.,             1.,         0.25},

    ----------

    Конус

    ID      Первая точка        Вторая точка        Радиус диска                                                    Текстура    Размер
                                                    первой (где 10)                                                             Текстуры
                                                    и второй(где 3)
                                                    точек           Поворот         Цвет

    {7.,    10., 10., 10.,      1., 1., 1.,         10., 3., 0.,    0., 0., 0.,     ?.,?.,?.,   0.,0.,0.,           1.,         0.25},

    ----------

    Закругленная по углам коробка

    ID      Начальная точка     Конец               Радиус          Поворот         Цвет                            Текстура    Размер текстуры

    {8.,    10., 10., 10.,      1., 1., 1.,         10., 0., 0.,    ?., ?., ?.,     ?.,?.,?.,   0.,0.,0.,           1.,         0.25},

    ----------

    Пончик

    ID      Начальная точка     Размер  Толщина                     Поворот         Цвет                            Текстура    Размер текстуры

    {9.,    10., 10., 10.,      1.,     0.5,    0., 0., 0., 0.,     ?., ?., ?.,     ?.,?.,?.,   0.,0.,0.,           1.,         0.25},

    ----------

    Склон

    ID          Начальная точка     Размер                      Поворот         Цвет                                    Текстура    Размер текстуры

    {10.,       10., 10., 10.,      0.5., 0.5,  0.5,            ?., ?., ?.,     ?., ?., ?.,     0., 0., 0., 0.,0.,0.,   1.,         0.25},

    ----------

    Бесконечный пол

    ID          Положение по оси Y                                                  Цвет                                Текстура   Размер текстуры

    {11.,       0.3,                0., 0., 0.,0.,0., 0., 0., 0.,0.,0.,0.,          ?.,?.,?.,   0.,0.,0.,               1.,        0.25},

    ----------

    Цилиндр

    ID          Первая точка        Вторая точка    Толщина                     Цвет                      Текстура    Размер текстуры

    {12.,       10., 10., 10.,      40.,20.,10.,    2.,     0., 0.,0.,0.,0.,    ?.,?.,?.,   0.,0.,0.,     1.,         0.25},

    ----------

    Эллипсоид

    ID          Начальная точка     Конец                                   Цвет                           Текстура    Размер текстуры

    {13.,       10., 10., 10.,      40.,40.,30.,    0., 0., 0.,0.,0.,0.,    ?.,?.,?.,   0.,0.,0.,0.,       1.,         0.25}

};
*/

#include "Intersectors.glsl"

struct SceneInfo {
    float Distance;
    float Obj;
    int ID;
    vec2 UV;
    vec3 Col;
};

SceneInfo Scene(vec3 RayOrigin, vec3 RayDirection)
{
    float Distance = 100000.0;
    float Obj = -1.0;
    int ID;
    vec2 UV = vec2(-1.0);
    vec3 Col;
    vec3 IntersectUV;

    for (int i = 0; i < ubo.ObjectsCount; i++)
    {
        if (ubo.ObjectMaps[i][0] == 2.)
        {
            IntersectUV = TriangleIntersect(RayOrigin, RayDirection, vec3(ubo.ObjectMaps[i][1],
                ubo.ObjectMaps[i][2], ubo.ObjectMaps[i][3]), vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], 
                    ubo.ObjectMaps[i][6]), vec3(ubo.ObjectMaps[i][7], ubo.ObjectMaps[i][8], ubo.ObjectMaps[i][9])
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                UV   = IntersectUV.yz;
                Col  = vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]);
            }
        }

        if (ubo.ObjectMaps[i][0] == 3.)
        {
            IntersectUV = QuadIntersect(RayOrigin, RayDirection, vec3(ubo.ObjectMaps[i][1], 
                        ubo.ObjectMaps[i][2], ubo.ObjectMaps[i][3]), vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], 
                            ubo.ObjectMaps[i][6]), vec3(ubo.ObjectMaps[i][7], ubo.ObjectMaps[i][8], 
                                ubo.ObjectMaps[i][9]), vec3(ubo.ObjectMaps[i][10], ubo.ObjectMaps[i][11], 
                                    ubo.ObjectMaps[i][12])
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                UV   = IntersectUV.yz;
                Col  = vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]);
            }
        }

        if (ubo.ObjectMaps[i][0] == 4.)
        {
            vec3 BoxNormal;
            IntersectUV.xy = BoxIntersect(RayOrigin + vec3(ubo.ObjectMaps[i][1], ubo.ObjectMaps[i][2],
                ubo.ObjectMaps[i][3]), RayDirection, vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], 
                    ubo.ObjectMaps[i][6]), BoxNormal, RotateX(ubo.ObjectMaps[i][10]) * 
                    RotateY(ubo.ObjectMaps[i][11]) * RotateZ(ubo.ObjectMaps[i][12])
            );

            ObjectNormal[i][0] = BoxNormal.x;
            ObjectNormal[i][1] = BoxNormal.y;
            ObjectNormal[i][2] = BoxNormal.z;

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]);
            }
        }

        if (ubo.ObjectMaps[i][0] == 5.)
        {
            IntersectUV.x = SphereIntersect(RayOrigin, RayDirection, vec3(ubo.ObjectMaps[i][1],
                ubo.ObjectMaps[i][2], ubo.ObjectMaps[i][3]), ubo.ObjectMaps[i][4]
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]);
            }
        }

        if (ubo.ObjectMaps[i][0] == 6.)
        {
            IntersectUV.x = CapsuleIntersect(RayOrigin, RayDirection, vec3(ubo.ObjectMaps[i][1],
                ubo.ObjectMaps[i][2], ubo.ObjectMaps[i][3]), vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], ubo.ObjectMaps[i][6]),
                    ubo.ObjectMaps[i][7]
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]);
            }
        }

        if (ubo.ObjectMaps[i][0] == 7.)
        {
            vec3 ConeNormal;
            IntersectUV.x = ConeIntersect(RayOrigin, RayDirection, vec3(ubo.ObjectMaps[i][1], ubo.ObjectMaps[i][2],
                ubo.ObjectMaps[i][3]), vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], ubo.ObjectMaps[i][6]), ubo.ObjectMaps[i][7],
                    ubo.ObjectMaps[i][8], ConeNormal
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                ObjectNormal[i][0] = ConeNormal.x;
                ObjectNormal[i][1] = ConeNormal.y;
                ObjectNormal[i][2] = ConeNormal.z;

                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = sqrt(vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]));
            }
        }

        if (ubo.ObjectMaps[i][0] == 8.)
        {
            IntersectUV.x = RoundBoxIntersect(RayOrigin + vec3(ubo.ObjectMaps[i][1], ubo.ObjectMaps[i][2],
                ubo.ObjectMaps[i][3]), RayDirection, vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], ubo.ObjectMaps[i][6]),
                    ubo.ObjectMaps[i][7], RotateX(ubo.ObjectMaps[i][10]) * RotateY(ubo.ObjectMaps[i][11])
                    * RotateZ(ubo.ObjectMaps[i][12])
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = sqrt(vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]));
            }
        }

        if (ubo.ObjectMaps[i][0] == 9.)
        {
            IntersectUV.x = DonutIntersect(RayOrigin + vec3(ubo.ObjectMaps[i][1], ubo.ObjectMaps[i][2],
                ubo.ObjectMaps[i][3]), RayDirection, vec2(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5])
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = sqrt(vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]));
            }
        }

        if (ubo.ObjectMaps[i][0] == 10.)
        {
            vec3 WedgeNormal;
            IntersectUV.x = WedgeIntersect(RayOrigin + vec3(ubo.ObjectMaps[i][1], ubo.ObjectMaps[i][2],
                ubo.ObjectMaps[i][3]), RayDirection, vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], ubo.ObjectMaps[i][6]),
                    WedgeNormal, RotateX(ubo.ObjectMaps[i][10]) * RotateY(ubo.ObjectMaps[i][11])
                        * RotateZ(ubo.ObjectMaps[i][12])
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                ObjectNormal[i][0] = WedgeNormal.x;
                ObjectNormal[i][1] = WedgeNormal.y;
                ObjectNormal[i][2] = WedgeNormal.z;

                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = sqrt(vec3(ubo.ObjectMaps[i][10], ubo.ObjectMaps[i][11], ubo.ObjectMaps[i][12]));
            }
        }

        if (ubo.ObjectMaps[i][0] == 11.)
        {
            IntersectUV.x = (ubo.ObjectMaps[i][1]-RayOrigin.y) / RayDirection.y;

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = sqrt(vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]));
            }
        }

        if (ubo.ObjectMaps[i][0] == 12.)
        {
            vec3 CylinderNormal;
            IntersectUV.x = CylinderIntersect(RayOrigin, RayDirection, vec3(ubo.ObjectMaps[i][1],
                ubo.ObjectMaps[i][2], ubo.ObjectMaps[i][3]), vec3(ubo.ObjectMaps[i][4], ubo.ObjectMaps[i][5], ubo.ObjectMaps[i][6]),
                    ubo.ObjectMaps[i][7], CylinderNormal
            );

            if (IntersectUV.x > 0.0 && IntersectUV.x < Distance)
            {
                ObjectNormal[i][0] = CylinderNormal.x;
                ObjectNormal[i][1] = CylinderNormal.y;
                ObjectNormal[i][2] = CylinderNormal.z;

                Distance = IntersectUV.x;
                Obj  = ubo.ObjectMaps[i][0];
                ID   = i;
                Col  = sqrt(vec3(ubo.ObjectMaps[i][13], ubo.ObjectMaps[i][14], ubo.ObjectMaps[i][15]));
            }

        }
    }

    return SceneInfo(Distance,Obj,ID,UV,Col);
}

// СМ. https://iquilezles.org/articles/intersectors/ для реализации
vec3 CalcNormal(vec3 Position, float Obj, int ID) // Нормали нужны чтобы добавить блики объектам
{
    if (Obj == 2.)
    {
        vec3 Vertex1 = vec3(ubo.ObjectMaps[ID][1], ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]);
        vec3 Vertex2 = vec3(ubo.ObjectMaps[ID][4], ubo.ObjectMaps[ID][5], ubo.ObjectMaps[ID][6]);
        vec3 Vertex3 = vec3(ubo.ObjectMaps[ID][7], ubo.ObjectMaps[ID][8], ubo.ObjectMaps[ID][9]);
        return normalize(cross(Vertex2 - Vertex1, Vertex3 - Vertex1));
    }
    else
        if (Obj == 3.)
    {
        vec3 Vertex1 = vec3(ubo.ObjectMaps[ID][1], ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]);
        vec3 Vertex2 = vec3(ubo.ObjectMaps[ID][4], ubo.ObjectMaps[ID][5], ubo.ObjectMaps[ID][6]);
        vec3 Vertex3 = vec3(ubo.ObjectMaps[ID][7], ubo.ObjectMaps[ID][8], ubo.ObjectMaps[ID][9]);
        vec3 Vertex4 = vec3(ubo.ObjectMaps[ID][10], ubo.ObjectMaps[ID][11], ubo.ObjectMaps[ID][12]);

        return normalize(cross(Vertex3 - Vertex2, Vertex4 - Vertex2));

    }
    else
        if (Obj == 4.)
    {
        return vec3(ubo.ObjectMaps[ID][16], ubo.ObjectMaps[ID][17], ubo.ObjectMaps[ID][18]);
        return vec3(ObjectNormal[ID][0], ObjectNormal[ID][1], ObjectNormal[ID][2]);
    }
    else
        if (Obj == 5.)
    {
        return normalize(Position - vec3(ubo.ObjectMaps[ID][1], ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]));
    }
    else
        if (Obj == 6.)
    {
        vec3  ba = vec3(ubo.ObjectMaps[ID][4], ubo.ObjectMaps[ID][5], ubo.ObjectMaps[ID][6]) - vec3(ubo.ObjectMaps[ID][1],
                       ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]);
        vec3  pa = Position - vec3(ubo.ObjectMaps[ID][1], ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]);
        float h = clamp(dot(pa,ba)/dot(ba,ba),0.0,1.0);

        return (pa - h*ba)/ubo.ObjectMaps[ID][7];
    }
    else
        if (Obj == 7.)
    {
        return vec3(ObjectNormal[ID][0], ObjectNormal[ID][1], ObjectNormal[ID][2]);
    }
    else
        if (Obj == 8.)
    {
        vec3 Pos = vec3(ubo.ObjectMaps[ID][1], ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]);
        vec3 Size = vec3(ubo.ObjectMaps[ID][4], ubo.ObjectMaps[ID][5], ubo.ObjectMaps[ID][6]);

        return sign(Pos)*normalize(max(abs(Position+Pos)-Size, 0.));
    }
    else
        if (Obj == 9.) // FIXME пончик выглядит странно
    {
        return normalize(Position * (dot(Position, Position) - ubo.ObjectMaps[ID][5] * ubo.ObjectMaps[ID][5]
            - ubo.ObjectMaps[ID][4] * ubo.ObjectMaps[ID][4] * vec3(1., 1., -1.)));
    }
    else
        if (Obj == 10.)
    {
        return vec3(ObjectNormal[ID][0], ObjectNormal[ID][1], ObjectNormal[ID][2]);
    }
    else
        if (Obj == 11.)
    {
        return vec3(0., normalize(Position.y), 0.);
    }
    else
        if (Obj == 12.)
    {
        return vec3(ObjectNormal[ID][0], ObjectNormal[ID][1], ObjectNormal[ID][2]);
    }
    else
        if (Obj == 13.)
    {
    // TODO как мне мсделать элипс который бы начинался с одной  точки до другой
        // как куб
        // TODO добавить эллипс я что то про него забыл
        return vec3(ObjectNormal[ID][0], ObjectNormal[ID][1], ObjectNormal[ID][2]);
    }

    return vec3(1.0,1.0,1.0);
}

vec3 CalcMaterial(vec3 Position, float Obj, int ID)
{
    vec3 Material = vec3(0.0);

    if (Obj == 2.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.25 * Position.x, 0.25 * -Position.y)).xyz;
    }
    else
        if (Obj == 3.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.25 * Position.x, 0.25 * -Position.y)).xyz;
    }
    else
        if (Obj == 4.)
    {
        Material = abs(ObjectNormal[ID][0]) *
            texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * Position.y, 
                        0.5 * -Position.z + 0.5)).xyz +
            abs(ObjectNormal[ID][1]) *
                texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * 
                            -Position.z + 0.5, 0.5 * Position.x + 0.5)).xyz +
            abs(ObjectNormal[ID][2]) *
                texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * 
                            Position.x + 0.5, 0.5 * -Position.y)).xyz;
        Material *= 0.35;
    }
    else
        if (Obj == 5.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5*Position.x + 0.5, 0.5*-Position.y
            + 0.5)).xyz;
    }
    else
        if (Obj == 6.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.25*Position.x, 0.25*-Position.y
            + 0.5)).xyz;
    }
    else
        if (Obj == 7.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.25*Position.x, 0.25*-Position.y
            + 0.5)).xyz;
    }
    else
        if (Obj == 8.)
    {
        vec3 Pos = vec3(ubo.ObjectMaps[ID][1], ubo.ObjectMaps[ID][2], ubo.ObjectMaps[ID][3]);
        vec3 Size = vec3(ubo.ObjectMaps[ID][4], ubo.ObjectMaps[ID][5], ubo.ObjectMaps[ID][6]);

        vec3 ObjectPos = Position;
        vec3 OtrNormal = sign(Pos)*normalize(max(abs(Position+Pos)-Size, 0.));

        Material = abs(OtrNormal.x) *
        texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * ObjectPos.y, 0.5 * -ObjectPos.z + 0.5)).xyz +
            abs(OtrNormal.y) *
                texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * -ObjectPos.z+ 0.5, 0.5*ObjectPos.x+ 0.5)).xyz +
            abs(OtrNormal.z) *
                texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * ObjectPos.x + 0.5, 0.5 * -ObjectPos.y)).xyz;
        Material *= 0.35;
    }
    else
        if (Obj == 9.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5*Position.x + 0.5, 0.5*-Position.y
                    + 0.5)).xyz;
    }
    else
        if (Obj == 10.)
    {
        vec3 ObjectPos = Position;
        vec3 OtrNormal = vec3(ubo.ObjectMaps[ID][16], ubo.ObjectMaps[ID][17], ubo.ObjectMaps[ID][18]);

        Material = abs(ObjectNormal[ID][0]) * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * ObjectPos.y, 0.5 *
                    -ObjectPos.z + 0.5)).xyz +
            abs(ObjectNormal[ID][1]) * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * -ObjectPos.z+ 0.5, 0.5 *
                        ObjectPos.x + 0.5)).xyz +
            abs(ObjectNormal[ID][2]) * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.5 * ObjectPos.x+ 0.5, 0.5 *
                        -ObjectPos.y)).xyz;
        Material *= 0.35;
    }
    else
        if (Obj == 11.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], 0.25 * Position.xz).xyz;
    }
    else
        if (Obj == 12.)
    {
        Material = 0.35 * texture(Textures[nonuniformEXT(int(ubo.ObjectMaps[ID][19] - 1.0))], vec2(0.25 * Position.x, 0.25 * -Position.y
                    + 0.5)).xyz;
    }
    else
        if (Obj == 13.)
    {

    }

    return Material;
}

// TODO сделать тени
float CalcShadow(vec3 RayOrigin, vec3 RayDirection, float K)
{
    return step(Scene(RayOrigin,RayOrigin).Distance,K);
}

// Белые плитки как текстурки
// https://iquilezles.org/articles/checkerfiltering
/*float Checkers(vec2 p)
{
    vec2 w = fwidth(p) + 0.001;
    vec2 i = 2.0*(abs(fract((p-0.5*w)*0.5)-0.5)-abs(fract((p+0.5*w)*0.5)-0.5))/w;
    return 0.5 - 0.5*i.x*i.y;
}*/

vec3 pattern(vec2 uv)
{
    vec3 Col = vec3(0.6);
    Col += 0.4 * smoothstep(-0.01, 0.01, cos(uv.x * 0.5) * cos(uv.y * 0.5));
    Col *= smoothstep(-1.0, -0.98, cos(uv.x)) * smoothstep(-1.0, -0.98, cos(uv.y));

    return Col;
}

// Одна координата GLSL в экранную координату окна
int ConvertGlslCoord(float InputCoord, int ScreenSize)
{
     return int(((InputCoord + 1) / 2.0) * ScreenSize);
}

float MenuText(vec2 uv, ivec2 Resolution)
{
    float Col = 0.0;
    vec2 center = Resolution/2.0;

    center.y -= Resolution.y;
    center.x -= Resolution.x / 5.5;

    print_pos = floor(vec2(center.x, center.y / 2));

   // Col += print_integer(ubo.Framerate, 4, uv);
    Col += char(ch_B,uv);
    Col += char(ch_i,uv);
    Col += char(ch_t,uv);
    Col += char(ch_3,uv);
    Col += char(ch_D,uv);

    print_pos = floor(vec2(center.x / ubo.MenuButtonsPos, center.y));

    Col += char(rus_I,uv);
    Col += char(rus_g,uv);
    Col += char(rus_r,uv);
    Col += char(rus_a,uv);
    Col += char(rus_t,uv);
    Col += char(rus_myagki_znak,uv);

    print_pos = floor(vec2((center.x * (2 / ubo.MenuButtonsPos)), center.y));

    Col += char(rus_N,uv);
    Col += char(rus_a,uv);
    Col += char(rus_s,uv);
    Col += char(rus_t,uv);
    Col += char(rus_r,uv);
    Col += char(rus_o,uv);
    Col += char(rus_y,uv);
    Col += char(rus_k,uv);
    Col += char(rus_i,uv);

    print_pos = floor(vec2((center.x * (3 / ubo.MenuButtonsPos)), center.y));

    Col += char(rus_M,uv);
    Col += char(rus_o,uv);
    Col += char(rus_d,uv);
    Col += char(rus_bl,uv);

    print_pos = floor(vec2((center.x * (4 / ubo.MenuButtonsPos)), center.y));

    Col += char(rus_T,uv);
    Col += char(rus_i,uv);
    Col += char(rus_t,uv);
    Col += char(rus_r,uv);
    Col += char(rus_bl,uv);

    print_pos = floor(vec2((center.x * (5 / ubo.MenuButtonsPos)), center.y));

    Col += char(rus_V,uv);
    Col += char(rus_bl,uv);
    Col += char(rus_h,uv);
    Col += char(rus_o,uv);
    Col += char(rus_d,uv);

    return Col;
}

float AddFigureContextMenuText(vec2 uv, ivec2 Resolution)
{
    float Col = 0.0;
    print_pos = floor(vec2(0.5,0.5));// ConvertGlslCoord(-0.8, Resolution.x), ConvertGlslCoord(0.7, Resolution.y)

   // Col += print_integer(ubo.Framerate, 4, uv);
    Col += char(rus_S,uv);
    Col += char(rus_o,uv);
    Col += char(rus_z,uv);
    Col += char(rus_d,uv);
    Col += char(rus_a,uv);
    Col += char(rus_t,uv);
    Col += char(rus_myagki_znak,uv);

    return Col;
}

void main()
{
    ivec2 Resolution = ivec2(ubo.WindowWidth, ubo.WindowHeight);

    // Координаты на экране от 0 до 1
    vec2 ScreenCoord = (-Resolution.xy + 2.0*gl_FragCoord.xy)/Resolution.y;
    ScreenCoord.y *= -1; // Чтобы не было верх ногами

    vec3 RayOrigin = ubo.PlayerPosXYZ; // Позиция луча
    vec3 RayDirection = normalize(vec3(ScreenCoord,-1.8)); // Направление луча

    vec2 duv = floor(gl_FragCoord.xy / DOWN_SCALE);
    duv.y *= -1;

   // for (int i = 0; i < ubo.ObjectsCount; i++)
   // {
   //     for (int v = 0; v < 21; v++)
   //     {
   //         ObjectMap[i][v] = ubo.ObjectMaps[i][v];
   //     }
   // }

    if (ubo.EngineStatus == 2)
    {
        RayDirection *= RotateY(ubo.MenuButtonsPos);
    }

    if (ubo.EngineStatus == 3)
    {
        RayDirection *= RotateX(ubo.CamRotationX);
        RayDirection *= RotateY(ubo.CamRotationY);
    }

    vec3 Sun = mix(vec3(.3), vec3(.3,.5,.8), smoothstep(-.2, .23, RayDirection.y))
    + 2. * vec3(.7,.5,.2) * pow(max(0., dot(RayDirection,normalize(vec3(-1.,.4,1.9)))), 10.);
    //vec3 Sky = mix(vec3(0.0, 0.7494, 1.0), vec3(0.7203, 0.989, 1.0), sin(dot(vec3(0.0, 1.0, 0.0),
    //               rd) + 0.5));

    vec3 Sky = mix(vec3(.3), vec3(.3,.5,.8), sin(dot(vec3(0.0, 1.0, 0.0),
                                                     RayDirection) + 0.5));

    vec3 Col = Sun;

    SceneInfo SceneMap = Scene(RayOrigin, RayDirection);

    float Dist = SceneMap.Distance;
    float Object = SceneMap.Obj;
    int ObjectID = SceneMap.ID;
    vec2 SceneXY = SceneMap.UV; // координаты xy и uv это тоже самое

    if (Object > 2.0 && Dist < 100.0)
    {
        vec3 Position = RayOrigin + Dist * RayDirection; // Позиция на каком пикселе сейчас
        vec3 Normal = CalcNormal(Position, Object, ObjectID);
        Normal = faceforward(Normal, RayDirection, Normal);
        vec3 Lighting = normalize(vec3(0.7,0.6,0.3));
        vec3 hal = normalize(-RayDirection + Lighting);
        float Diffuse = clamp(dot(Normal, Lighting), 0.0, 1.0); // Отражение света объектом
        float Ambience = clamp( 0.5 + 0.5*dot(Normal,Sky), 0.0, 1.0 ); // Атмосфера
    //  float Checkboard = Checkers( 0.5*pos.xz );
  //      float Shadow = CalcShadow( pos + Normal*0.001, lig, 32.0 );

//      Col = mix( Col*3.0*(vec3(0.2,0.3,0.4)+vec3(0.8,0.7,0.6)*Shadow),
        //                     Col, 1.0-exp(-0.02*Dist) );
        // Col = (abs(o-2.0)<0.1) ? pattern(SceneXY*32.0) : vec3(1.0);
        //      Col  = 4.0*vec3(1.00,0.80,0.60)*Diffuse*Shadow;

        // Закрашиваем пиксель в цвет объекта

        vec3 Material = CalcMaterial(Position, Object, ObjectID);

        if (Material != vec3(0.0))
        {
            Col = vec3(0.0);
            Col = Material;
        }
        else
        {
            Col = vec3(SceneMap.Col);
        }

        // Освещение
        Col *= vec3(0.2,0.3,0.4)*Ambience + vec3(1.0,0.9,0.7)*Diffuse;

        // Блики
        Col += 0.4*pow(clamp(dot(hal,Normal),0.0,1.0),12.0)*Diffuse;

        // Туман
        Col = mix(Col, Sky, 1.0-exp(-0.00009*Dist*Dist));
    }

    // Медленнее?? делает картинку ярче?? или превращает в ргб
    Col = sqrt(clamp(Col,0.0,1.0));

    // Сделать отображение освещения плавным
    Col += fract(sin(gl_FragCoord.x*vec3(13,1,11)+gl_FragCoord.y*vec3(1,7,5))*158.391832)/255.0;

    // Гамма-коррекция
   // Col = vec3(pow(Col, vec3(1./Gamma)));

    // Далее - гуи. Ей не нужна гамма-корекция

    if (ubo.EngineStatus == 2)
    {
        // Текст
        Col = mix(Col, vec3(1.), MenuText(duv, Resolution));

        if (ubo.MenuWindowMode == 1)
        {
            Col = mix(Col, vec3(0., 0., 0.), DrawRectangle(vec2(-0.6, 0.1), vec2(1.2, 1.0), 
                        ScreenCoord));

            Col = mix(Col, vec3(0., 1., 0.), DrawRectangle(vec2(-0.5, -0.4), vec2(0.3, 0.1), 
                        ScreenCoord));

            Col = mix(Col, vec3(1., 0., 0.), DrawRectangle(vec2(0.5, 0.1), vec2(0.1, 0.1), 
                        ScreenCoord));
        }
    }

    if (ubo.EngineStatus == 3)
    {
    // Кнопки-тянулки для перемещения обьектов
    
    // Перемещение объекта по X
    Col = mix(Col, texture(Textures[nonuniformEXT(21)], vec2(ScreenCoord.x + 0.1, 
    (ScreenCoord.y * -1)) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(-0.8, 0.9), 0.1, ScreenCoord));

    // Перемещение объекта по Y
    Col = mix(Col, texture(Textures[nonuniformEXT(22)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(-0.6, 0.9), 0.1, ScreenCoord));

    // Перемещение объекта по Z
    Col = mix(Col, texture(Textures[nonuniformEXT(23)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(-0.4, 0.9), 0.1, ScreenCoord));

    // Поворот объекта влево-вправо
    Col = mix(Col, texture(Textures[nonuniformEXT(24)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(-0.2, 0.9), 0.1, ScreenCoord));

    // Поворот объекта вверх-вниз
    Col = mix(Col, texture(Textures[nonuniformEXT(25)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(0.0, 0.9), 0.1, ScreenCoord));

    // Поворот наклонить обьект
    Col = mix(Col, texture(Textures[nonuniformEXT(26)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(0.2, 0.9), 0.1, ScreenCoord));

    // Масштабировать объект по X
    Col = mix(Col, texture(Textures[nonuniformEXT(27)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(0.4, 0.9), 0.1, ScreenCoord));

    // Масштабировать объект по Y
    Col = mix(Col, texture(Textures[nonuniformEXT(28)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(0.6, 0.9), 0.1, ScreenCoord));

    // Масштабировать объект по Z
    Col = mix(Col, texture(Textures[nonuniformEXT(29)], vec2(ScreenCoord.x + 0.1, (ScreenCoord.y * -1)
                    ) / vec2(0.2, 0.2)).xyz, DrawCircle(vec2(0.8, 0.9), 0.1, ScreenCoord));

    // Кнопка для открытия списка создания новой фигуры на сцене
    Col = mix(Col, vec3(0., 0., 0.), DrawRectangle(vec2(-0.8, 0.7), vec2(0.1, 0.1), 
                        ScreenCoord));

    // Спец-кнопка создать первую точку для обьекта 
    Col = mix(Col, vec3(1., 0., 0.), DrawRectangle(vec2(-0.6, 0.7), vec2(0.2, 0.1), 
                        ScreenCoord));

    // Спец-кнопка создать вторую точку для обьекта 
    Col = mix(Col, vec3(0., 1., 0.), DrawRectangle(vec2(-0.6, 0.5), vec2(0.2, 0.1), 
                        ScreenCoord));
    
    // Кнопка из списка создать шар 
    Col = mix(Col, vec3(0., 0., 0.), DrawRectangle(vec2(-0.6, 0.3), vec2(0.2, 0.1), 
                        ScreenCoord));
   
    // Кнопка из списка создать куб
    Col = mix(Col, vec3(0., 0., 0.), DrawRectangle(vec2(-0.6, 0.1), vec2(0.2, 0.1), 
                        ScreenCoord));

    Col = mix(Col, vec3(1.), AddFigureContextMenuText(duv, Resolution));

    }

    // Вывод на экран
    outColor = vec4(Col, 1.0);
}

// Пример использования текстур
// Col = texture(texSampler, Position);
//
//
// TODO 
//
// Кнопка для открытия списка выбора текстуры для обьекта

