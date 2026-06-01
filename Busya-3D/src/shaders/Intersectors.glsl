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

// см https://iquilezles.org/articles/intersectors/ для реализации

float dot2(in vec3 Vertex) 
{
    return dot(Vertex,Vertex);
}

float cross2d(in vec2 a, in vec2 b)
{
    return a.x*b.y - a.y*b.x;
}

const int lut[4] = int[](1,2,0,1);

mat3 RotateX(float Theta)
{
    float c = cos(Theta);
    float s = sin(Theta);
    return mat3(
               vec3(1, 0, 0),
               vec3(0, c, -s),
               vec3(0, s, c)
           );
}

mat3 RotateY(float Theta)
{
    float c = cos(Theta);
    float s = sin(Theta);
    return mat3(
               vec3(c, 0, s),
               vec3(0, 1, 0),
               vec3(-s, 0, c)
           );
}

mat3 RotateZ(float Theta)
{
    float c = cos(Theta);
    float s = sin(Theta);
    return mat3(
               vec3(c, -s, 0),
               vec3(s, c, 0),
               vec3(0, 0, 1)
           );
}

mat3 NoRotate()
{
    return mat3(
               vec3(1, 0, 0),
               vec3(0, 1, 0),
               vec3(0, 0, 1)
           );
}

vec3 TriangleIntersect(vec3 RayOrigin, vec3 RayDirection, vec3 v0, vec3 v1, vec3 v2 )
{
    vec3 v1v0 = v1 - v0;
    vec3 v2v0 = v2 - v0;
    vec3 rov0 = RayOrigin - v0;

#if 0
    float d = 1.0/determinant(mat3(v1v0, v2v0, -RayDirection ));
    float u =   d*determinant(mat3(rov0, v2v0, -RayDirection ));
    float v =   d*determinant(mat3(v1v0, rov0, -RayDirection ));
    float t =   d*determinant(mat3(v1v0, v2v0, rov0));
#else

    vec3  n = cross( v1v0, v2v0 );
    vec3  q = cross( rov0, RayDirection );
    float d = 1.0/dot( RayDirection, n );
    float u = d*dot( -q, v2v0 );
    float v = d*dot(  q, v1v0 );
    float t = d*dot( -n, rov0 );
#endif    

    if(min(u, v)<0.0 || (u+v)>1.0 ) t = -1.0; 
    
    return vec3(t, u, v);
}

float TriangleOcclusion(vec3 pos, vec3 nor, vec3 v0, vec3 v1, vec3 v2)
{
    vec3 a = normalize(v0-pos);
    vec3 b = normalize(v1-pos);
    vec3 c = normalize(v2-pos);

    float s = -sign(dot(v0-pos,cross(v0-v1,v2-v1)));
    
    float r = dot(nor,normalize(cross(a,b))) * acos(dot(a,b)) +
              dot(nor,normalize(cross(b,c))) * acos(dot(b,c)) +
              dot(nor,normalize(cross(c,a))) * acos(dot(c,a));
    
    return 1.0-max(0.0,s*r)/6.2831;
}

vec3 QuadIntersect(vec3 RayOrigin, vec3 RayDirection, vec3 v0, vec3 v1, vec3 v2, vec3 v3)
{
    vec3 a = v1 - v0;
    vec3 b = v3 - v0;
    vec3 c = v2 - v0;
    vec3 p = RayOrigin - v0;

    // Пересечение с плоскостью
    vec3 nor = cross(a,b);
    float t = -dot(p,nor)/dot(RayDirection,nor);
    if( t<0.0 ) return vec3(-1.0);
    
    // Пересечение с точкой
    vec3 pos = p + t*RayDirection;

    // Выбираем плоскость проекции
    vec3 mor = abs(nor);
    int id = (mor.x>mor.y && mor.x>mor.z ) ? 0 : 
             (mor.y>mor.z)                 ? 1 : 
                                             2 ;

    int idu = lut[id  ];
    int idv = lut[id+1];
    
    // Проекция в 2D
    vec2 kp = vec2( pos[idu], pos[idv] );
    vec2 ka = vec2( a[idu], a[idv] );
    vec2 kb = vec2( b[idu], b[idv] );
    vec2 kc = vec2( c[idu], c[idv] );
    
    // Найти барицентрические координаты четырехугольника
    vec2 kg = kc-kb-ka;

    float k0 = cross2d( kp, kb );
    float k2 = cross2d( kc-kb, ka );        // float k2 = cross2d( kg, ka );
    float k1 = cross2d( kp, kg ) - nor[id]; // float k1 = cross2d( kb, ka ) + cross2d( kp, kg );
    
    // Если ребра параллельны то это линейное уравнение
    float u, v;
    if( abs(k2)<0.00001 )
    {
        v = -k0/k1;
        u = cross2d( kp, ka )/k1;
    }
    else
    {
        // Иначе это квадратное уравнение
        float w = k1*k1 - 4.0*k0*k2;
        if( w<0.0 ) return vec3(-1.0);
        w = sqrt( w );

        float ik2 = 1.0/(2.0*k2);

                             v = (-k1 - w)*ik2; 
        if( v<0.0 || v>1.0 ) v = (-k1 + w)*ik2;
        
        u = (kp.y - ka.y * v) / (kb.y + kg.y * v);
    }
    
    if( u<0.0 || u>1.0 || v<0.0 || v>1.0) return vec3(-1.0);
    
    return vec3(t, u, v);
}

vec2 BoxIntersect(vec3 RayOrigin, vec3 RayDirection, vec3 boxSize, out vec3 OutNormal, mat3 Rotation) 
{
    vec3 m = 1.0/RayDirection; // может выполнять предварительные вычисления при обходе набора 
                               // выровненных прямоугольников
    vec3 n = m*RayOrigin;   // может выполнять предварительные вычисления при обходе набора выровненных прямоугольников
    vec3 k = abs(m)*boxSize;
    vec3 t1 = -n - k;
    vec3 t2 = -n + k;
    float tN = max( max( t1.x, t1.y ), t1.z );
    float tF = min( min( t2.x, t2.y ), t2.z );
    
    if( tN>tF || tF<0.0) 
        return vec2(-1.0); // Не пересекается
    
    OutNormal = (tN>0.0) ? step(vec3(tN),t1) : // Камера снаружи коробки
                           step(t2,vec3(tF));  // Камера внутри коробки
    OutNormal *= -sign(RayDirection);
    
    return vec2(tN, tF);
}

float SphereIntersect(vec3 RayOrigin, vec3 RayDirection, vec3 ce, float ra )
{
    vec3 oc = RayOrigin - ce;
    float b = dot( oc, RayDirection );
    vec3 qc = oc - b*RayDirection;
    float h = ra*ra - dot( qc, qc );
    if( h<0.0 ) return -1.0;
    return -b - sqrt( h );
}

// pa и pb это концы капсулы а радиус это ra
float CapsuleIntersect( in vec3 RayOrigin, in vec3 RayDirection, in vec3 pa, in vec3 pb, in float ra )
{
    vec3  ba = pb - pa;
    vec3  oa = RayOrigin - pa;
    float baba = dot(ba,ba);
    float bard = dot(ba,RayDirection);
    float baoa = dot(ba,oa);
    float rdoa = dot(RayDirection,oa);
    float oaoa = dot(oa,oa);
    float a = baba      - bard*bard;
    float b = baba*rdoa - baoa*bard;
    float c = baba*oaoa - baoa*baoa - ra*ra*baba;
    float h = b*b - a*c;
    if( h >= 0.0 )
    {
        float t = (-b-sqrt(h))/a;
        float y = baoa + t*bard;
        // Тело
        if( y>0.0 && y<baba ) return t;
        // Концы
        vec3 oc = (y <= 0.0) ? oa : RayOrigin - pb;
        b = dot(RayDirection,oc);
        c = dot(oc,oc) - ra*ra;
        h = b*b - c;
        if( h>0.0 ) return -b - sqrt(h);
    }
    return -1.0;
}


// pa и pb это концы конуса ы а радиус это ra и rb
float ConeIntersect( in vec3 RayOrigin, in vec3 RayDirection, in vec3 pa, in vec3 pb, in float ra, in float rb, out vec3 OutNormal )
{
    OutNormal = vec3(-1.0);
    vec3  ba = pb - pa;
    vec3  oa = RayOrigin - pa;
    vec3  ob = RayOrigin - pb;
    float m0 = dot(ba,ba);
    float m1 = dot(oa,ba);
    float m2 = dot(RayDirection,ba);
    float m3 = dot(RayDirection,oa);
    float m5 = dot(oa,oa);
    float m9 = dot(ob,ba); 
    
    // caps
    if( m1<0.0 )
    {
        if( dot2(oa*m2-RayDirection*m1)<(ra*ra*m2*m2) ) // отложенное деление

        {
            OutNormal = vec3(-ba*inversesqrt(m0));
            return -m1/m2;
    
        }
    }
    else if( m9>0.0 )
    {
        float t = -m9/m2;                     // Не отложенное деление
        if( dot2(ob+RayDirection*t)<(rb*rb) )
        {
            OutNormal = vec3(ba*inversesqrt(m0));
            return t;
        }
    }
    
    // тело
    float rr = ra - rb;
    float hy = m0 + rr*rr;
    float k2 = m0*m0    - m2*m2*hy;
    float k1 = m0*m0*m3 - m1*m2*hy + m0*ra*(rr*m2*1.0        );
    float k0 = m0*m0*m5 - m1*m1*hy + m0*ra*(rr*m1*2.0 - m0*ra);
    float h = k1*k1 - k2*k0;
    if( h<0.0 ) return -1.0; // Не пересекается
    float t = (-k1-sqrt(h))/k2;
    float y = m1 + t*m2;
    if( y<0.0 || y>m0 ) return -1.0; // Не пересекается
    
    OutNormal = normalize(m0*(m0*(oa+t*RayDirection)+rr*ba*ra)-ba*hy*y);
    
    return t; 
}

float RoundBoxIntersect( in vec3 RayOrigin, in vec3 RayDirection, in vec3 size, in float rad, mat3 Rotation )
{
    // Границы коробки
    vec3 m = 1.0/RayDirection;
    vec3 n = m*RayOrigin*Rotation;
    vec3 k = abs(m)*(size+rad);
    vec3 t1 = -n - k;
    vec3 t2 = -n + k;
    float tN = max( max( t1.x, t1.y ), t1.z );
    float tF = min( min( t2.x, t2.y ), t2.z );
    if( tN>tF || tF<0.0) return -1.0;
    float t = tN;

    // преобразование в первый октант
    vec3 pos = RayOrigin+t*RayDirection;
    vec3 s = sign(pos);
    RayOrigin  *= s;
    RayDirection  *= s;
    pos *= s;
        
    // Лица
    pos -= size;
    pos = max( pos.xyz, pos.yzx );
    if( min(min(pos.x,pos.y),pos.z) < 0.0 ) return t;

    // Предварительные вычисления
    vec3 oc = RayOrigin - size;
    vec3 dd = RayDirection*RayDirection;
    vec3 oo = oc*oc;
    vec3 od = oc*RayDirection;
    float ra2 = rad*rad;

    t = 1e20;        

    // угол
    {
    float b = od.x + od.y + od.z;
    float c = oo.x + oo.y + oo.z - ra2;
    float h = b*b - c;
    if( h>0.0 ) t = -b-sqrt(h);
    }
    // край X
    {
    float a = dd.y + dd.z;
    float b = od.y + od.z;
    float c = oo.y + oo.z - ra2;
    float h = b*b - a*c;
    if( h>0.0 )
    {
        h = (-b-sqrt(h))/a;
        if( h>0.0 && h<t && abs(RayOrigin.x+RayDirection.x*h)<size.x ) t = h;
    }
    }
    // край Y
    {
    float a = dd.z + dd.x;
    float b = od.z + od.x;
    float c = oo.z + oo.x - ra2;
    float h = b*b - a*c;
    if( h>0.0 )
    {
        h = (-b-sqrt(h))/a;
        if( h>0.0 && h<t && abs(RayOrigin.y+RayDirection.y*h)<size.y ) t = h;
    }
    }
    // край Z
    {
    float a = dd.x + dd.y;
    float b = od.x + od.y;
    float c = oo.x + oo.y - ra2;
    float h = b*b - a*c;
    if( h>0.0 )
    {
        h = (-b-sqrt(h))/a;
        if( h>0.0 && h<t && abs(RayOrigin.z+RayDirection.z*h)<size.z ) t = h;
    }
    }

    if( t>1e19 ) t=-1.0;
    
    return t;
}

float DonutIntersect( in vec3 RayOrigin, in vec3 RayDirection, in vec2 tor )
{
   float po = 1.0;
    
    float Ra2 = tor.x*tor.x;
    float ra2 = tor.y*tor.y;
    
    float m = dot(RayOrigin,RayOrigin);
    float n = dot(RayOrigin,RayDirection);

    // Границы сферы
    {
    float h = n*n - m + (tor.x+tor.y)*(tor.x+tor.y);
    if( h<0.0 ) return -1.0;
    }
    
    // Уравнение четвертой степени
    float k = (m - ra2 - Ra2)/2.0;
    float k3 = n;
    float k2 = n*n + Ra2*RayDirection.z*RayDirection.z + k;
    float k1 = k*n + Ra2*RayOrigin.z*RayDirection.z;
    float k0 = k*k + Ra2*RayOrigin.z*RayOrigin.z - Ra2*ra2;
    
    // предотвращаем слишком близкое к нулю значение |c1|
    if( abs(k3*(k3*k3 - k2) + k1) < 0.01 )
    {
        po = -1.0;
        float tmp=k1; k1=k3; k3=tmp;
        k0 = 1.0/k0;
        k1 = k1*k0;
        k2 = k2*k0;
        k3 = k3*k0;
    }

    float c2 = 2.0*k2 - 3.0*k3*k3;
    float c1 = k3*(k3*k3 - k2) + k1;
    float c0 = k3*(k3*(-3.0*k3*k3 + 4.0*k2) - 8.0*k1) + 4.0*k0;

    
    c2 /= 3.0;
    c1 *= 2.0;
    c0 /= 3.0;
    
    float Q = c2*c2 + c0;
    float R = 3.0*c0*c2 - c2*c2*c2 - c1*c1;
    
    
    float h = R*R - Q*Q*Q;
    float z = 0.0;
    if( h < 0.0 )
    {
        // 4 пересечений
        float sQ = sqrt(Q);
        z = 2.0*sQ*cos(acos(R/(sQ*Q)) / 3.0);
    }
    else
    {
        // 2 пересечения
        float sQ = pow(sqrt(h) + abs(R), 1.0/3.0);
        z = sign(R)*abs( sQ + Q/sQ );
    }       
    z = c2 - z;
    
    float d1 = z   - 3.0*c2;
    float d2 = z*z - 3.0*c0;
    if( abs(d1) < 1.0e-4 )
    {
        if( d2 < 0.0 ) return -1.0;
        d2 = sqrt(d2);
    }
    else
    {
        if( d1 < 0.0 ) return -1.0;
        d1 = sqrt( d1/2.0 );
        d2 = c1/d1;
    }

    //----------------------------------
    
    float result = 1e20;

    h = d1*d1 - z + d2;
    if( h > 0.0 )
    {
        h = sqrt(h);
        float t1 = -d1 - h - k3; t1 = (po<0.0)?2.0/t1:t1;
        float t2 = -d1 + h - k3; t2 = (po<0.0)?2.0/t2:t2;
        if( t1 > 0.0 ) result=t1; 
        if( t2 > 0.0 ) result=min(result,t2);
    }

    h = d1*d1 - z - d2;
    if( h > 0.0 )
    {
        h = sqrt(h);
        float t1 = d1 - h - k3;  t1 = (po<0.0)?2.0/t1:t1;
        float t2 = d1 + h - k3;  t2 = (po<0.0)?2.0/t2:t2;
        if( t1 > 0.0 ) result=min(result,t1);
        if( t2 > 0.0 ) result=min(result,t2);
    }

    return result;
}

float WedgeIntersect( in vec3 RayOrigin, in vec3 RayDirection, in vec3 size, out vec3 OutNormal, mat3 Rotation)
{
    OutNormal = vec3(-1.0);
    // Пересечение плоскости коробки
    vec3 m  = 1.0/RayDirection;
    vec3 z = vec3(RayDirection.x>=0.0?1.0:-1.0, RayDirection.y>=0.0?1.0:-1.0, RayDirection.z>=0.0?1.0:-1.0);
    vec3 k = size*z;
    vec3 t1 = (-RayOrigin - k)*m;
    vec3 t2 = (-RayOrigin + k)*m;
    float tn = max(max(t1.x, t1.y), t1.z);
    float tf = min(min(t2.x, t2.y), t2.z);

    if( tn>tf ) 
        return -1.0;

    // bool с плоскостью
    float k1 = size.y*RayOrigin.x - size.x*RayOrigin.y;
    float k2 = size.x*RayDirection.y - size.y*RayDirection.x;
    float tp = k1/k2;

    if( k1>tn*k2 )
    {
        OutNormal = -step(tn,t1)*z;
        return tn; // коробка
    }
    if( tp>tn && tp<tf )
    {
        OutNormal = normalize(vec3(-size.y,size.x,0.0));
        return tp; // плоскость
    }
    return -1.0;
}

float CylinderIntersect( in vec3 RayOrigin, in vec3 RayDirection, in vec3 a, in vec3 b, float ra, out vec3 OutNormal)
{
    OutNormal = vec3(-1.0);
    vec3  ba = b  - a;
    vec3  oc = RayOrigin - a;
    float baba = dot(ba,ba);
    float bard = dot(ba,RayDirection);
    float baoc = dot(ba,oc);
    float k2 = baba            - bard*bard;
    float k1 = baba*dot(oc,RayDirection) - baoc*bard;
    float k0 = baba*dot(oc,oc) - baoc*baoc - ra*ra*baba;
    float h = k1*k1 - k2*k0;

    if( h<0.0 ) 
    {
        return -1.0; // Не пересекается
    }
    h = sqrt(h);
    float t = (-k1-h)/k2;
    // Тело
    float y = baoc + t*bard;
    if( y>0.0 && y<baba ) 
    {
        OutNormal = (oc+t*RayDirection - ba*y/baba)/ra;
        return t;
    }
    // Концы
    t = ( ((y<0.0) ? 0.0 : baba) - baoc)/bard;
    
    if (abs(k1+k2*t)<h)
    {
        OutNormal = ba*sign(y)/sqrt(baba);
        return t;
    }

    return -1.0; // Не пересекается
}
