#ifndef TRANSFORMS_H
#define TRANSFORMS_H

#include <DirectXMath.h>
#include "Points.h"

template<typename T>
class Transform2D
{
public:
    Transform2D() : m_points(nullptr), m_pointCount(0) { Identity(); }
    Transform2D(Point2D<T> * points, int count) : m_points(points), m_pointCount(count) { Identity(); }
    Transform2D(const Transform2D&) = delete;
    Transform2D& operator=(const Transform2D&) = delete;
    ~Transform2D() = default;
    void SetPoints(Point2D<T>* points, int count) { m_points = points; m_pointCount = count; }
    void ApplyTransform(); //最終計算
public: //変換方法
    void Identity() { m_transformMatrix = DirectX::XMMatrixIdentity(); }
    void Translate(T tx, T ty);
    void Translate(T tx, T ty, const Point2D<T>& center);
    void Scale(T sx, T sy);
    void Scale(T sx, T sy, const Point2D<T>& center);
    void Rotate(T angle); //2D回転(原点周り)
    void Rotate(T angle, const Point2D<T>& center); //指定した点を中心に回転する
    void ReflectX() { Scale(-1.0f, 1.0f); }
    void ReflectY() { Scale(1.0f, -1.0f); }
    void ReflectOrigin() { Scale(-1.0f, -1.0f); }
    void ShearX(T d);
    void ShearX(T d, const Point2D<T>& center);
    void ShearY(T g);
    void ShearY(T g, const Point2D<T>& center);
private:
    Point2D<T>* m_points;                //ポイント配列ポインタ
    int m_pointCount;                    //ポイント数
    DirectX::XMMATRIX m_transformMatrix; //DirectX変換行列(2x2を3x3として表現)
};

template<typename T>
class Transform3D
{
public:
    Transform3D() : m_points(nullptr), m_pointCount(0) { Identity(); }
    Transform3D(Point3D<T>* points, int count) : m_points(points), m_pointCount(count) { Identity(); }
    Transform3D(const Transform3D&) = delete;
    Transform3D& operator=(const Transform3D&) = delete;
    ~Transform3D() = default;
    void SetPoints(Point3D<T>* points, int count) { m_points = points; m_pointCount = count; }
    void ApplyTransform(); //最終計算
public: //変換方法
    void Identity() { m_transformMatrix = DirectX::XMMatrixIdentity(); }
    void Translate(T tx, T ty, T tz);
    void Translate(T tx, T ty, T tz, const Point3D<T>& center);
    void Scale(T sx, T sy, T sz);
    void Scale(T sx, T sy, T sz, const Point3D<T>& center);
    void Rotate(T angleX, T angleY, T angleZ);
    void Rotate(T angleX, T angleY, T angleZ, const Point3D<T>& center);
    void RotateX(T angle);
    void RotateX(T angle, const Point3D<T>& center);
    void RotateY(T angle);
    void RotateY(T angle, const Point3D<T>& center);
    void RotateZ(T angle);
    void RotateZ(T angle, const Point3D<T>& center);
    void ReflectX() { Scale(1.0f, -1.0f, -1.0f); }
    void ReflectY() { Scale(-1.0f, 1.0f, -1.0f); }
    void ReflectZ() { Scale(-1.0f, -1.0f, 1.0f); }
    void ReflectXOY() { Scale(1.0f, 1.0f, -1.0f); }
    void ReflectYOZ() { Scale(-1.0f, 1.0f, 1.0f); }
    void ReflectZOX() { Scale(1.0f, -1.0f, 1.0f); }
    void ShearX(T d, T g);
    void ShearX(T d, T g, const Point3D<T>& center);
    void ShearY(T b, T h);
    void ShearY(T b, T h, const Point3D<T>& center);
    void ShearZ(T c, T f);
    void ShearZ(T c, T f, const Point3D<T>& center);
private:
    Point3D<T>* m_points;                   //ポイント配列ポインタ
    int m_pointCount;                       //ポイント数
    DirectX::XMMATRIX m_transformMatrix;    //DirectX変換行列(3x3を4x4として表現)
};


/*------------------------------------------------------------------------------
   Transform2D関数
------------------------------------------------------------------------------*/
template<typename T>
void Transform2D<T> ::ApplyTransform()
{
    if (!m_points || m_pointCount <= 0) return;

    for (int i = 0; i < m_pointCount; i++)
    {
        //DirectXベクトル(z=0、w=1)を作成する
        DirectX::XMVECTOR point = DirectX::XMVectorSet(
            m_points[i].x,
            m_points[i].y,
            0.0f,
            1.0f
        );

        //変換行列の適用
        point = DirectX::XMVector4Transform(point, m_transformMatrix);

        //ポイントの座標を更新する(ZとWは無視する)
        m_points[i].x = DirectX::XMVectorGetX(point);
        m_points[i].y = DirectX::XMVectorGetY(point);
    }

    //単位行列をリセットする
    Identity();
}

template<typename T>
void Transform2D<T>::Translate(T tx, T ty)
{
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixTranslation(tx, ty, 0.0f)
    );
}

template<typename T>
void Transform2D<T>::Translate(T tx, T ty, const Point2D<T>& center)
{

    Translate(-center.x, -center.y);
    Translate(tx, ty);
    Translate(center.x, center.y);
}

template<typename T>
void Transform2D<T>::Scale(T sx, T sy)
{
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixScaling(sx, sy, 1.0f)
    );
}

template<typename T>
void Transform2D<T>::Scale(T sx, T sy, const Point2D<T>& center)
{
    Translate(-center.x, -center.y);
    Scale(sx, sy);
    Translate(center.x, center.y);
}

template<typename T>
void Transform2D<T>::Rotate(T angle)
{
    T radians = DirectX::XMConvertToRadians(angle);
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixRotationZ(radians) //2D回転はZ軸周りの回転と同じです
    );
}

template<typename T>
void Transform2D<T>::Rotate(T angle, const Point2D<T>& center)
{
    Translate(-center.x, -center.y);
    Rotate(angle);
    Translate(center.x, center.y);
}

template<typename T>
void Transform2D<T>::ShearX(T d)
{
    DirectX::XMMATRIX shearMatrix = DirectX::XMMatrixSet(
        1.0f, d, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    m_transformMatrix = DirectX::XMMatrixMultiply(m_transformMatrix, shearMatrix);
}

template<typename T>
void Transform2D<T>::ShearX(T d, const Point2D<T>& center)
{
    Translate(-center.x, -center.y);
    ShearX(d);
    Translate(center.x, center.y);
}

template<typename T>
void Transform2D<T>::ShearY(T g)
{
    DirectX::XMMATRIX shearMatrix = DirectX::XMMatrixSet(
        1.0f, 0.0f, 0.0f, 0.0f,
        g, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    m_transformMatrix = DirectX::XMMatrixMultiply(m_transformMatrix, shearMatrix);
}

template<typename T>
void Transform2D<T>::ShearY(T g, const Point2D<T>& center)
{
    Translate(-center.x, -center.y);
    ShearY(g);
    Translate(center.x, center.y);
}


/*------------------------------------------------------------------------------
   Transform3D関数
------------------------------------------------------------------------------*/
template<typename T>
void Transform3D<T>::ApplyTransform()
{
    if (!m_points || m_pointCount <= 0) return;

    for (int i = 0; i < m_pointCount; i++)
    {
        //DirectXベクトルを作成する
        DirectX::XMVECTOR point = DirectX::XMVectorSet(
            m_points[i].x,
            m_points[i].y,
            m_points[i].z,
            1.0f
        );

        //変換行列の適用
        point = DirectX::XMVector4Transform(point, m_transformMatrix);

        //ポイントの座標を更新する
        m_points[i].x = DirectX::XMVectorGetX(point);
        m_points[i].y = DirectX::XMVectorGetY(point);
        m_points[i].z = DirectX::XMVectorGetZ(point);
    }

    //単位行列をリセットする
    Identity();
}

template<typename T>
void Transform3D<T>::Translate(T tx, T ty, T tz)
{
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixTranslation(tx, ty, tz)
    );
}

template<typename T>
void Transform3D<T>::Translate(T tx, T ty, T tz, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    Translate(tx, ty, tz);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::Scale(T sx, T sy, T sz)
{
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixScaling(sx, sy, sz)
    );
}

template<typename T>
void Transform3D<T>::Scale(T sx, T sy, T sz, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    Scale(sx, sy, sz);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::Rotate(T angleX, T angleY, T angleZ)
{
    RotateX(angleX);
    RotateY(angleY);
    RotateZ(angleZ);
}

template<typename T>
void Transform3D<T>::Rotate(T angleX, T angleY, T angleZ, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    RotateX(angleX);
    RotateY(angleY);
    RotateZ(angleZ);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::RotateX(T angle)
{
    T radians = DirectX::XMConvertToRadians(angle);
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixRotationX(radians)
    );
}

template<typename T>
void Transform3D<T>::RotateX(T angle, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    RotateX(angle);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::RotateY(T angle)
{
    T radians = DirectX::XMConvertToRadians(angle);
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixRotationY(radians)
    );
}

template<typename T>
void Transform3D<T>::RotateY(T angle, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    RotateY(angle);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::RotateZ(T angle)
{
    T radians = DirectX::XMConvertToRadians(angle);
    m_transformMatrix = DirectX::XMMatrixMultiply(
        m_transformMatrix,
        DirectX::XMMatrixRotationZ(radians)
    );
}

template<typename T>
void Transform3D<T>::RotateZ(T angle, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    RotateZ(angle);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::ShearX(T d, T g)
{
    DirectX::XMMATRIX shearMatrix = DirectX::XMMatrixSet(
        1.0f, d, g, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    m_transformMatrix = DirectX::XMMatrixMultiply(m_transformMatrix, shearMatrix);
}

template<typename T>
void Transform3D<T>::ShearX(T d, T g, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    ShearX(d, g);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::ShearY(T b, T h)
{
    DirectX::XMMATRIX shearMatrix = DirectX::XMMatrixSet(
        1.0f, 0.0f, 0.0f, 0.0f,
        b, 1.0f, h, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    m_transformMatrix = DirectX::XMMatrixMultiply(m_transformMatrix, shearMatrix);
}

template<typename T>
void Transform3D<T>::ShearY(T b, T h, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    ShearY(b, h);
    Translate(center.x, center.y, center.z);
}

template<typename T>
void Transform3D<T>::ShearZ(T c, T f)
{
    DirectX::XMMATRIX shearMatrix = DirectX::XMMatrixSet(
        1.0f, 0.0f, c, 0.0f,
        0.0f, 1.0f, f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    );
    m_transformMatrix = DirectX::XMMatrixMultiply(m_transformMatrix, shearMatrix);
}

template<typename T>
void Transform3D<T>::ShearZ(T c, T f, const Point3D<T>& center)
{
    Translate(-center.x, -center.y, -center.z);
    ShearZ(c, f);
    Translate(center.x, center.y, center.z);
}
#endif