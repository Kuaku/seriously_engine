#include "collision_utils.hpp"
#include <cmath>
#include <algorithm>

namespace CollisionUtils
{
    bool circleVsCircle(float x1, float y1, float r1,
                       float x2, float y2, float r2)
    {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float distanceSquared = dx * dx + dy * dy;
        float radiusSum = r1 + r2;
        return distanceSquared <= (radiusSum * radiusSum);
    }

    bool circleVsRect(float circleX, float circleY, float radius,
                     float rectX, float rectY, float width, float height)
    {
        // Find the closest point on the rectangle to the circle center
        float halfWidth = width * 0.5f;
        float halfHeight = height * 0.5f;

        float closestX = std::max(rectX - halfWidth, std::min(circleX, rectX + halfWidth));
        float closestY = std::max(rectY - halfHeight, std::min(circleY, rectY + halfHeight));

        // Calculate distance between circle center and closest point
        float dx = circleX - closestX;
        float dy = circleY - closestY;
        float distanceSquared = dx * dx + dy * dy;

        return distanceSquared <= (radius * radius);
    }

    bool rectVsRect(float x1, float y1, float w1, float h1,
                   float x2, float y2, float w2, float h2)
    {
        // AABB collision detection
        float halfW1 = w1 * 0.5f;
        float halfH1 = h1 * 0.5f;
        float halfW2 = w2 * 0.5f;
        float halfH2 = h2 * 0.5f;

        float left1 = x1 - halfW1;
        float right1 = x1 + halfW1;
        float top1 = y1 + halfH1;
        float bottom1 = y1 - halfH1;

        float left2 = x2 - halfW2;
        float right2 = x2 + halfW2;
        float top2 = y2 + halfH2;
        float bottom2 = y2 - halfH2;

        return !(right1 < left2 || left1 > right2 || bottom1 > top2 || top1 < bottom2);
    }

    bool checkShapeCollision(Shape shape1, float x1, float y1, float r1, float w1, float h1,
                            Shape shape2, float x2, float y2, float r2, float w2, float h2)
    {
        if (shape1 == CIRCLE && shape2 == CIRCLE) {
            return circleVsCircle(x1, y1, r1, x2, y2, r2);
        }
        else if (shape1 == CIRCLE && shape2 == RECTANGLE) {
            return circleVsRect(x1, y1, r1, x2, y2, w2, h2);
        }
        else if (shape1 == RECTANGLE && shape2 == CIRCLE) {
            return circleVsRect(x2, y2, r2, x1, y1, w1, h1);
        }
        else if (shape1 == RECTANGLE && shape2 == RECTANGLE) {
            return rectVsRect(x1, y1, w1, h1, x2, y2, w2, h2);
        }

        return false;
    }

    // Collision resolution implementations
    bool resolveCircleVsCircle(float x1, float y1, float r1,
                              float x2, float y2, float r2,
                              float& outDX, float& outDY)
    {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float distanceSquared = dx * dx + dy * dy;
        float radiusSum = r1 + r2;

        if (distanceSquared >= (radiusSum * radiusSum)) {
            return false; // No collision
        }

        float distance = std::sqrt(distanceSquared);

        // Avoid division by zero
        if (distance < 0.0001f) {
            // Circles are at the same position, push in arbitrary direction
            outDX = radiusSum;
            outDY = 0.0f;
            return true;
        }

        // Calculate overlap amount
        float overlap = radiusSum - distance;

        // Calculate normalized direction from circle2 to circle1
        float dirX = dx / distance;
        float dirY = dy / distance;

        // MTV to push circle1 away from circle2
        outDX = -dirX * overlap;
        outDY = -dirY * overlap;

        return true;
    }

    bool resolveCircleVsRect(float circleX, float circleY, float radius,
                            float rectX, float rectY, float width, float height,
                            float& outDX, float& outDY)
    {
        // Find the closest point on the rectangle to the circle center
        float halfWidth = width * 0.5f;
        float halfHeight = height * 0.5f;

        float closestX = std::max(rectX - halfWidth, std::min(circleX, rectX + halfWidth));
        float closestY = std::max(rectY - halfHeight, std::min(circleY, rectY + halfHeight));

        // Calculate distance between circle center and closest point
        float dx = circleX - closestX;
        float dy = circleY - closestY;
        float distanceSquared = dx * dx + dy * dy;

        if (distanceSquared >= (radius * radius)) {
            return false; // No collision
        }

        float distance = std::sqrt(distanceSquared);

        // Check if circle center is inside rectangle
        if (distance < 0.0001f) {
            // Circle center is inside rectangle
            // Push out in the direction of smallest overlap
            float leftDist = (circleX - (rectX - halfWidth));
            float rightDist = ((rectX + halfWidth) - circleX);
            float topDist = ((rectY + halfHeight) - circleY);
            float bottomDist = (circleY - (rectY - halfHeight));

            float minDist = std::min({leftDist, rightDist, topDist, bottomDist});

            if (minDist == leftDist) {
                outDX = -(leftDist + radius);
                outDY = 0.0f;
            } else if (minDist == rightDist) {
                outDX = rightDist + radius;
                outDY = 0.0f;
            } else if (minDist == topDist) {
                outDX = 0.0f;
                outDY = topDist + radius;
            } else {
                outDX = 0.0f;
                outDY = -(bottomDist + radius);
            }
        } else {
            // Normal case: push circle away from closest point
            float overlap = radius - distance;
            float dirX = dx / distance;
            float dirY = dy / distance;

            outDX = dirX * overlap;
            outDY = dirY * overlap;
        }

        return true;
    }

    bool resolveRectVsRect(float x1, float y1, float w1, float h1,
                          float x2, float y2, float w2, float h2,
                          float& outDX, float& outDY)
    {
        // AABB collision detection first
        float halfW1 = w1 * 0.5f;
        float halfH1 = h1 * 0.5f;
        float halfW2 = w2 * 0.5f;
        float halfH2 = h2 * 0.5f;

        float left1 = x1 - halfW1;
        float right1 = x1 + halfW1;
        float top1 = y1 + halfH1;
        float bottom1 = y1 - halfH1;

        float left2 = x2 - halfW2;
        float right2 = x2 + halfW2;
        float top2 = y2 + halfH2;
        float bottom2 = y2 - halfH2;

        // Check if there's no collision
        if (right1 < left2 || left1 > right2 || bottom1 > top2 || top1 < bottom2) {
            return false; // No collision
        }

        // Calculate overlap on each axis
        float overlapLeft = right1 - left2;
        float overlapRight = right2 - left1;
        float overlapTop = top2 - bottom1;
        float overlapBottom = top1 - bottom2;

        // Find the minimum overlap (MTV direction)
        float minOverlap = std::min({overlapLeft, overlapRight, overlapTop, overlapBottom});

        // Push rect1 out based on minimum overlap
        if (minOverlap == overlapLeft) {
            outDX = -overlapLeft;
            outDY = 0.0f;
        } else if (minOverlap == overlapRight) {
            outDX = overlapRight;
            outDY = 0.0f;
        } else if (minOverlap == overlapTop) {
            outDX = 0.0f;
            outDY = overlapTop;
        } else {
            outDX = 0.0f;
            outDY = -overlapBottom;
        }

        return true;
    }

    bool resolveShapeCollision(Shape shape1, float x1, float y1, float r1, float w1, float h1,
                              Shape shape2, float x2, float y2, float r2, float w2, float h2,
                              float& outDX, float& outDY)
    {
        if (shape1 == CIRCLE && shape2 == CIRCLE) {
            return resolveCircleVsCircle(x1, y1, r1, x2, y2, r2, outDX, outDY);
        }
        else if (shape1 == CIRCLE && shape2 == RECTANGLE) {
            return resolveCircleVsRect(x1, y1, r1, x2, y2, w2, h2, outDX, outDY);
        }
        else if (shape1 == RECTANGLE && shape2 == CIRCLE) {
            // Swap and invert the result
            bool result = resolveCircleVsRect(x2, y2, r2, x1, y1, w1, h1, outDX, outDY);
            outDX = -outDX;
            outDY = -outDY;
            return result;
        }
        else if (shape1 == RECTANGLE && shape2 == RECTANGLE) {
            return resolveRectVsRect(x1, y1, w1, h1, x2, y2, w2, h2, outDX, outDY);
        }

        return false;
    }
}
