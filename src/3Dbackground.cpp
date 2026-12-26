#include "../include/GV.h"

struct VtPm_t {
    float x, y;
    float u, v;
};

VtPm_t VtPm[6]={{-1,1,0,0},{1,1,1,0},{-1,-1,0,1},{1,-1,1,1},{-1,-1,0,1},{1,1,1,0}};

void IniObj(int graph,int textureSize,int left,int top,int right,int bottom,float halfWidth,float halfHeight,int mode,float front,float frontLimit,float backLimit,float back,float x,float y,int slices)
{
    int i;
    float uOffset, vOffset, scaleU, scaleV;
    if (ObjectNum >= OBJECT_NUM_MAX - 1) {
#ifndef NDEBUG
        printfDx("オブジェクトの登録数が上限を超えました\n");
#endif
        return;
    }
    i = ObjectNum++;
    Object[i].Img = graph;
    Object[i].ImgSize = textureSize;
    Object[i].ImgX1 = left;
    Object[i].ImgY1 = top;
    Object[i].ImgX2 = right;
    Object[i].ImgY2 = bottom;
    Object[i].LargeX = halfWidth;
    Object[i].LargeY = halfHeight;
    Object[i].Type = mode;
    Object[i].FromZ = front;
    Object[i].FadeFromZ = frontLimit;
    Object[i].FadeToZ = backLimit;
    Object[i].ToZ = back;
    Object[i].ObchindMax = OBCHILD_MAX;
    if (Object[i].Type == 0)
        Object[i].ObchindMax = slices;
    if (Object[i].ObchindMax - 1 <= 0) {
#ifndef NDEBUG
        printfDx("Object[%d] の表示数が不正です\n",i);
#endif
        return;
    }
    Object[i].Zhaba = (Object[i].FromZ - Object[i].ToZ) / (Object[i].ObchindMax - 1);
    uOffset = (float)Object[i].ImgX1 / Object[i].ImgSize;
    scaleU = (float)(Object[i].ImgX2 - Object[i].ImgX1) / Object[i].ImgSize;
    vOffset = (float)Object[i].ImgY1 / Object[i].ImgSize;
    scaleV = (float)(Object[i].ImgY2 - Object[i].ImgY1) / Object[i].ImgSize;
    for (int j = 0; j < Object[i].ObchindMax; j++) {
        Object[i].ObChild[j].x = x;
        Object[i].ObChild[j].y = y;
        Object[i].ObChild[j].z = Object[i].ToZ - Object[i].Zhaba + Object[i].Zhaba * j;
        for (int k = 0; k < 6; k++) {
            Object[i].ObChild[j].Vertex[k].a = 255;
            Object[i].ObChild[j].Vertex[k].b = 255;
            Object[i].ObChild[j].Vertex[k].g = 255;
            Object[i].ObChild[j].Vertex[k].r = 255;
            Object[i].ObChild[j].Vertex[k].u = scaleU * VtPm[k].u + uOffset;
            Object[i].ObChild[j].Vertex[k].v = scaleV * VtPm[k].v + vOffset;
        }
    }
}


void ClacObject()
{
    int j, k;
    for (int i = 0; i < ObjectNum; i++) {
        for (j = 0; j < Object[i].ObchindMax; j++) {
            Object[i].ObChild[j].z -= 3.0;
            for (k = 0; k < 6; k++) {
                switch (Object[i].Type) {
                case 0:
                    Object[i].ObChild[j].Vertex[k].pos.x = Object[i].ObChild[j].x + Object[i].LargeX * VtPm[k].x;
                    Object[i].ObChild[j].Vertex[k].pos.y = Object[i].ObChild[j].y + Object[i].LargeY * VtPm[k].y;
                    Object[i].ObChild[j].Vertex[k].pos.z = Object[i].ObChild[j].z;
                    break;
                case 1:
                    Object[i].ObChild[j].Vertex[k].pos.x = Object[i].ObChild[j].x;
                    Object[i].ObChild[j].Vertex[k].pos.y = Object[i].ObChild[j].y + Object[i].LargeY * VtPm[k].y;
                    Object[i].ObChild[j].Vertex[k].pos.z = Object[i].ObChild[j].z + Object[i].Zhaba / 2 * VtPm[k].x;
                    break;
                case 2:
                    Object[i].ObChild[j].Vertex[k].pos.x = Object[i].ObChild[j].x + Object[i].LargeX * VtPm[k].x;
                    Object[i].ObChild[j].Vertex[k].pos.y = Object[i].ObChild[j].y;
                    Object[i].ObChild[j].Vertex[k].pos.z = Object[i].ObChild[j].z + Object[i].Zhaba / 2 * VtPm[k].y;
                    break;
                }
            }
        }
        if (Object[i].FromZ - Object[i].FadeFromZ <= 0.0) {
#ifndef NDEBUG
            printfDx("Object[%d] のFromZの範囲が不正です\n",i);
#endif
        } else if (Object[i].FadeToZ - Object[i].ToZ <= 0.0) {
#ifndef NDEBUG
            printfDx("Object[%d] のToZの範囲が不正です\n",i);
#endif
        } else {
            for (j = 0; j < Object[i].ObchindMax; j++) {
                if (Object[i].ObChild[j].z < Object[i].ToZ - Object[i].Zhaba * 0.5f) {
                    float under = Object[i].ToZ - Object[i].Zhaba * 0.5f - Object[i].ObChild[j].z;
                    Object[i].ObChild[j].z = Object[i].FromZ + Object[i].Zhaba * 0.5f - under;
                } else if (Object[i].ObChild[j].z > Object[i].FromZ + Object[i].Zhaba * 0.5f) {
                    float over = Object[i].ObChild[j].z - (Object[i].FromZ + Object[i].Zhaba * 0.5f);
                    Object[i].ObChild[j].z = Object[i].ToZ - Object[i].Zhaba * 0.5f + over;
                }
                for (k = 0; k < 6; k++) {
                    float z = Object[i].ObChild[j].Vertex[k].pos.z;
                    if (z <= Object[i].ToZ)
                        Object[i].ObChild[j].Vertex[k].a = 0;
                    else if (Object[i].ToZ < z && z < Object[i].FadeToZ)
                        Object[i].ObChild[j].Vertex[k].a = (unsigned char)(255.0 / (Object[i].FadeToZ - Object[i].ToZ) * (z - Object[i].ToZ));
                    else if (Object[i].FadeToZ <= z && z <= Object[i].FadeFromZ)
                        Object[i].ObChild[j].Vertex[k].a = 255;
                    else if (Object[i].FadeFromZ < z && z < Object[i].FromZ)
                        Object[i].ObChild[j].Vertex[k].a = (unsigned char)(255.0 / (Object[i].FromZ - Object[i].FadeFromZ) * (Object[i].FromZ - z));
                    else if (Object[i].FromZ <= z)
                        Object[i].ObChild[j].Vertex[k].a = 0;
                }
            }
        }
    }
}

void SwapObChild(ObChild_t *a, ObChild_t *b)
{
    ObChild_t temp = *a;
    *a = *b;
    *b = temp;
}

void SortObject()
{
    int j;
    for(int i=0;i<ObjectNum;i++)
        for(j=0;j<Object[i].ObchindMax;j++)
            for(int k=j+1;k<Object[i].ObchindMax;k++)
                if(Object[i].ObChild[j].z < Object[i].ObChild[k].z)
                    SwapObChild(&Object[i].ObChild[j],&Object[i].ObChild[k]);
}

void Main3Dbackground()
{
    int i,j;
    if (pauseState == PAUSE_NONE) {
        ClacObject();
        SortObject();
    }
    SetDrawArea(FX,FY,FX+FMX,FY+FMY);
    for(i=0;i<ObjectNum;i++)
        for(j=0;j<Object[i].ObchindMax;j++)
            DrawPolygon3D(Object[i].ObChild[j].Vertex,2,Object[i].Img,1);
    SetDrawArea(0,0,640,480);
}
