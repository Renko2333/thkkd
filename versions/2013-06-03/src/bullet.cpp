#include "../include/GV.h"

int bulletInsidePlayfield(int index)
{
    if (0.0 < bullets[index].x && bullets[index].x < FMX &&
        0.0 < bullets[index].y && bullets[index].y < FMY)
        return 1;
    return 0;
}

void clearProjectile(int index, ClearCommand command)
{
    if (command < 100 && bullets[index].clearProtection != 0)
        return;
    switch (command % 100)
    {
    case CLEAR_BULLET:
        if (bullets[index].state == BULLET_ACTIVE || bullets[index].state == BULLET_APPEARING)
        {
            bullets[index].state = BULLET_DISAPPEARING;
            bullets[index].lifecycleCount = 0;
            bullets[index].update = 0;
            if (bullets[index].blendMode == DX_BLENDMODE_NOBLEND)
                bullets[index].blendMode = DX_BLENDMODE_ALPHA;
        }
        break;
    case CLEAR_BUBBLE:
        bubbles[index].counter[0] = BUBBLE_CLOSE;
        break;
    }
}

int markBubblesContainingPlayer()
{
    int count = 0;
    double dx, dy, distance;
    for (int i = 0; i < BUBBLE_MAX; i++)
    {
        if (bubbles[i].active == 1)
        {
            dx = player.x - bubbles[i].x;
            dy = player.y - bubbles[i].y;
            distance = sqrt(dx * dx + dy * dy);
            if (distance < bubbles[i].radius)
            {
                bubbles[i].rangeMarker = 1;
                count++;
            }
        }
    }
    return count;
}

void setBulletColor(int index, int red, int green, int blue)
{
    bullets[index].red = red;
    bullets[index].green = green;
    bullets[index].blue = blue;
}

void updateProjectiles()
{
    int i;
    for (i = 0; i < BULLET_MAX; i++)
    {
        if (bullets[i].state == BULLET_ACTIVE)
        {
            shot_bullet[bullets[i].update](i);
            bullets[i].count++;
        }
        else if (bullets[i].state == BULLET_APPEARING)
        {
            if (bullets[i].kind == BULLET_ILLUSION)
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == ILLUSION_FADE-1)
                    bullets[i].state = BULLET_ACTIVE;
            }
            else if (bullets[i].kind == 18 || bullets[i].kind == 26 || bullets[i].kind == 30)
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 29)
                    bullets[i].state = BULLET_ACTIVE;
            }
            else
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 9)
                    bullets[i].state = BULLET_ACTIVE;
            }
        }
        else if (bullets[i].state == BULLET_DISAPPEARING)
        {
            if (bullets[i].kind == BULLET_ILLUSION)
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == ILLUSION_FADE)
                    bullets[i].state = BULLET_FREE;
            }
            else
            {
                bullets[i].lifecycleCount++;
                if (bullets[i].lifecycleCount == 10)
                    bullets[i].state = BULLET_FREE;
            }
        }
    }
    for (i = 0; i < BUBBLE_MAX; i++)
    {
        if (bubbles[i].active == 1)
        {
            shot_bullet[bubbles[i].update](i);
            bubbles[i].count++;
        }
    }
}

void clearAllProjectiles(ClearCommand command)
{
    switch (command % 100)
    {
    case CLEAR_BULLET:
        for (int i = 0; i < BULLET_MAX; i++)
        {
            if (bullets[i].state == BULLET_ACTIVE || bullets[i].state == BULLET_APPEARING)
                clearProjectile(i, command);
        }
        break;
    case CLEAR_BUBBLE:
        for (int i = 0; i < BUBBLE_MAX; i++)
            clearProjectile(i, command);
        break;
    }
}

int allocateProjectile(int kind, int pool, int red, int green, int blue,
                       int blendMode, int blendParam, int animated, int sound)
{
    int i;
    if (pool >= 1)
    {
        int end = pool * BULLET_GROUP_SIZE;
        for (i = nextBulletSlot[pool]; i < end; i++)
        {
            if (bullets[i].state == BULLET_FREE)
            {
                bullets[i].state = animated ? BULLET_APPEARING : BULLET_ACTIVE;
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].grazeTimer = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].noCollision = 0;
                bullets[i].scale = 1.0;
                bullets[i].slot = i;
                nextBulletSlot[pool] = i + 1;
                if (nextBulletSlot[pool] == end)
                    nextBulletSlot[0] = end - BULLET_GROUP_SIZE;
                setBulletColor(i, red, green, blue);
                soundRequests[sound] = 1;
                return i;
            }
        }
        for (i = end - BULLET_GROUP_SIZE; i < nextBulletSlot[pool]; i++)
        {
            if (bullets[i].state == BULLET_FREE)
            {
                bullets[i].state = animated ? BULLET_APPEARING : BULLET_ACTIVE;
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].grazeTimer = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].noCollision = 0;
                bullets[i].scale = 1.0;
                bullets[i].slot = i;
                nextBulletSlot[pool] = i + 1;
                if (nextBulletSlot[pool] == end)
                    nextBulletSlot[0] = end - BULLET_GROUP_SIZE;
                setBulletColor(i, red, green, blue);
                soundRequests[sound] = 1;
                return i;
            }
        }
    }
    else
    {
        for (i = nextBulletSlot[0]; i < BULLET_MAX; i++)
        {
            if (bullets[i].state == BULLET_FREE)
            {
                bullets[i].state = animated ? BULLET_APPEARING : BULLET_ACTIVE;
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].grazeTimer = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].noCollision = 0;
                bullets[i].scale = 1.0;
                bullets[i].slot = i;
                nextBulletSlot[0] = i + 1;
                if (nextBulletSlot[0] == BULLET_MAX)
                    nextBulletSlot[0] = 0;
                setBulletColor(i, red, green, blue);
                soundRequests[sound] = 1;
                return i;
            }
        }
        for (i = 0; i < nextBulletSlot[0]; i++)
        {
            if (bullets[i].state == BULLET_FREE)
            {
                bullets[i].state = animated ? BULLET_APPEARING : BULLET_ACTIVE;
                bullets[i].count = 0;
                bullets[i].lifecycleCount = 0;
                bullets[i].grazeTimer = 0;
                bullets[i].kind = kind;
                bullets[i].blendMode = blendMode;
                bullets[i].blendParam = blendParam;
                bullets[i].clearProtection = 0;
                bullets[i].noCollision = 0;
                bullets[i].scale = 1.0;
                bullets[i].slot = i;
                nextBulletSlot[0] = i + 1;
                if (nextBulletSlot[0] == BULLET_MAX)
                    nextBulletSlot[0] = 0;
                setBulletColor(i, red, green, blue);
                soundRequests[sound] = 1;
                return i;
            }
        }
    }
    return -1;
}

void createProjectileSpread(int kind, int pool, int red, int green, int blue,
                            int blendMode, int blendParam, double x, double y,
                            int count, double spacing, double speed, double angle,
                            int useAbsoluteAngle, int movement, int animated, int sound)
{
    double centerAngle;
    if (useAbsoluteAngle != 0)
        centerAngle = angle;
    else
        centerAngle = atan2(player.y - y, player.x - x) + angle;
    int halfCount = count / 2;
    int i, index;
    double shotAngle;
    if (count % 2 != 0)
    {
        for (i = -halfCount; i <= halfCount; i++)
        {
            index = allocateProjectile(kind, pool, red, green, blue, blendMode, blendParam, animated, sound);
            if (index != -1)
            {
                bullets[index].x = x;
                bullets[index].y = y;
                shotAngle = centerAngle + i * spacing;
                bullets[index].angle = shotAngle;
                bullets[index].speed = speed;
                bullets[index].moveX = cos(shotAngle) * speed;
                bullets[index].moveY = sin(shotAngle) * speed;
                initializeProjectileMotion(index, movement);
            }
        }
    }
    else
    {
        for (i = -halfCount + 1; i <= halfCount; i++)
        {
            index = allocateProjectile(kind, pool, red, green, blue, blendMode, blendParam, animated, sound);
            if (index != -1)
            {
                bullets[index].x = x;
                bullets[index].y = y;
                shotAngle = centerAngle + (i - 0.5) * spacing;
                bullets[index].angle = shotAngle;
                bullets[index].speed = speed;
                bullets[index].moveX = cos(shotAngle) * speed;
                bullets[index].moveY = sin(shotAngle) * speed;
                initializeProjectileMotion(index, movement);
            }
        }
    }
}
