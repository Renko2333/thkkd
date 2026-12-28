#include "../include/GV.h"

struct VtPm_t {
    float x, y;
    float u, v;
};

VtPm_t VtPm[6]={{-1,1,0,0},{1,1,1,0},{-1,-1,0,1},{1,-1,1,1},{-1,-1,0,1},{1,1,1,0}};

void IniObj(int graph,int textureSize,int left,int top,int right,int bottom,float halfWidth,float halfHeight,int mode,float front,float frontLimit,float backLimit,float back,float x,float y,int slices)
{
    int i;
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
    float ou1 = (float)Object[i].ImgX1 / Object[i].ImgSize, ou2 = (float)(Object[i].ImgX2 - Object[i].ImgX1) / Object[i].ImgSize;
    float ov1 = (float)Object[i].ImgY1 / Object[i].ImgSize, ov2 = (float)(Object[i].ImgY2 - Object[i].ImgY1) / Object[i].ImgSize;
    for (int j = 0; j < Object[i].ObchindMax; j++) {
        Object[i].ObChild[j].x = x;
        Object[i].ObChild[j].y = y;
        Object[i].ObChild[j].z = Object[i].ToZ - Object[i].Zhaba + Object[i].Zhaba * j;
        for (int k = 0; k < 6; k++) {
            Object[i].ObChild[j].Vertex[k].a = 255;
            Object[i].ObChild[j].Vertex[k].b = 255;
            Object[i].ObChild[j].Vertex[k].g = 255;
            Object[i].ObChild[j].Vertex[k].r = 255;
            Object[i].ObChild[j].Vertex[k].u = ou2 * VtPm[k].u + ou1;
            Object[i].ObChild[j].Vertex[k].v = ov2 * VtPm[k].v + ov1;
        }
    }
}


void ClacObject()
{
    int t, s, i;
    for (t = 0; t < ObjectNum; t++) {
        for (s = 0; s < Object[t].ObchindMax; s++) {
            Object[t].ObChild[s].z -= 3.0;
            for (i = 0; i < 6; i++) {
                switch (Object[t].Type) {
                case 0:
                    Object[t].ObChild[s].Vertex[i].pos.x = Object[t].ObChild[s].x + Object[t].LargeX * VtPm[i].x;
                    Object[t].ObChild[s].Vertex[i].pos.y = Object[t].ObChild[s].y + Object[t].LargeY * VtPm[i].y;
                    Object[t].ObChild[s].Vertex[i].pos.z = Object[t].ObChild[s].z;
                    break;
                case 1:
                    Object[t].ObChild[s].Vertex[i].pos.x = Object[t].ObChild[s].x;
                    Object[t].ObChild[s].Vertex[i].pos.y = Object[t].ObChild[s].y + Object[t].LargeY * VtPm[i].y;
                    Object[t].ObChild[s].Vertex[i].pos.z = Object[t].ObChild[s].z + Object[t].Zhaba / 2 * VtPm[i].x;
                    break;
                case 2:
                    Object[t].ObChild[s].Vertex[i].pos.x = Object[t].ObChild[s].x + Object[t].LargeX * VtPm[i].x;
                    Object[t].ObChild[s].Vertex[i].pos.y = Object[t].ObChild[s].y;
                    Object[t].ObChild[s].Vertex[i].pos.z = Object[t].ObChild[s].z + Object[t].Zhaba / 2 * VtPm[i].y;
                    break;
                }
            }
        }
        if (Object[t].FromZ - Object[t].FadeFromZ <= 0.0) {
#ifndef NDEBUG
            printfDx("Object[%d] のFromZの範囲が不正です\n",t);
#endif
        } else if (Object[t].FadeToZ - Object[t].ToZ <= 0.0) {
#ifndef NDEBUG
            printfDx("Object[%d] のToZの範囲が不正です\n",t);
#endif
        } else {
            for (s = 0; s < Object[t].ObchindMax; s++) {
                if (Object[t].ObChild[s].z < Object[t].ToZ - Object[t].Zhaba * 0.5f) {
                    float under = Object[t].ToZ - Object[t].Zhaba * 0.5f - Object[t].ObChild[s].z;
                    Object[t].ObChild[s].z = Object[t].FromZ + Object[t].Zhaba * 0.5f - under;
                } else if (Object[t].ObChild[s].z > Object[t].FromZ + Object[t].Zhaba * 0.5f) {
                    float over = Object[t].ObChild[s].z - (Object[t].FromZ + Object[t].Zhaba * 0.5f);
                    Object[t].ObChild[s].z = Object[t].ToZ - Object[t].Zhaba * 0.5f + over;
                }
                for (i = 0; i < 6; i++) {
                    float z = Object[t].ObChild[s].Vertex[i].pos.z;
                    if (z <= Object[t].ToZ)
                        Object[t].ObChild[s].Vertex[i].a = 0;
                    else if (Object[t].ToZ < z && z < Object[t].FadeToZ)
                        Object[t].ObChild[s].Vertex[i].a = (unsigned char)(255.0 / (Object[t].FadeToZ - Object[t].ToZ) * (z - Object[t].ToZ));
                    else if (Object[t].FadeToZ <= z && z <= Object[t].FadeFromZ)
                        Object[t].ObChild[s].Vertex[i].a = 255;
                    else if (Object[t].FadeFromZ < z && z < Object[t].FromZ)
                        Object[t].ObChild[s].Vertex[i].a = (unsigned char)(255.0 / (Object[t].FromZ - Object[t].FadeFromZ) * (Object[t].FromZ - z));
                    else if (Object[t].FromZ <= z)
                        Object[t].ObChild[s].Vertex[i].a = 0;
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
    int i, j, t;
    for(t=0;t<ObjectNum;t++)
        for(i=0;i<Object[t].ObchindMax;i++)
            for(j=i+1;j<Object[t].ObchindMax;j++)
                if(Object[t].ObChild[i].z < Object[t].ObChild[j].z)
                    SwapObChild(&Object[t].ObChild[i],&Object[t].ObChild[j]);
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
