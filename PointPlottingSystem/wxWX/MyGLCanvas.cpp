#include "MyGLCanvas.h"
#include <algorithm>
#include <GL/glu.h>
#include <vector>
#include <cmath>

wxBEGIN_EVENT_TABLE(MyGLCanvas, wxGLCanvas)
EVT_PAINT(MyGLCanvas::OnPaint)
wxEND_EVENT_TABLE()

MyGLCanvas::MyGLCanvas(wxWindow* parent)
    : wxGLCanvas(parent, wxID_ANY), context(this) 
{
    Bind(wxEVT_LEFT_DOWN, &MyGLCanvas::OnMouseDown, this);
    Bind(wxEVT_LEFT_UP, &MyGLCanvas::OnMouseUp, this);

    Bind(wxEVT_RIGHT_DOWN, &MyGLCanvas::OnRightDown, this);
    Bind(wxEVT_RIGHT_UP, &MyGLCanvas::OnRightUp, this);

    Bind(wxEVT_MOTION, &MyGLCanvas::OnMouseMove, this);
    Bind(wxEVT_MOUSEWHEEL, &MyGLCanvas::OnMouseWheel, this);
}
void MyGLCanvas::AddPoint(float x, float y, float z, float r /*= 1.0f*/, float g /*= 1.0f*/, float b /*= 0.0f*/)
{
    r = (r > 1.0f || r < 0) ? 1.0f : r;
    b = (b > 1.0f || b < 0) ? 1.0f : b;
    g = (g > 1.0f || g < 0) ? 0.0f : g;

    PointStruct obj;
    obj.SetXYZValue({ x, y, z });
    obj.SetRGB({ r, b, g });
    points.push_back(obj);

    UpdateTarget();

    Refresh(); // trigger redraw
}
void MyGLCanvas::OnMouseDown(wxMouseEvent& event) 
{
    rotating = true;
    lastMousePos = event.GetPosition();
}
void MyGLCanvas::OnMouseUp(wxMouseEvent& event) 
{
    rotating = false;
}
void MyGLCanvas::OnRightDown(wxMouseEvent& event) 
{
    panning = true;
    lastMousePos = event.GetPosition();
}
void MyGLCanvas::OnRightUp(wxMouseEvent& event) 
{
    panning = false;
}
void MyGLCanvas::OnMouseMove(wxMouseEvent& event) 
{

    if (!event.Dragging())
        return;

    int width, height;
    GetClientSize(&width, &height);

    wxPoint pos = event.GetPosition();

    float dx = pos.x - lastMousePos.x;
    float dy = pos.y - lastMousePos.y;

    if (rotating) {
        angleY += dx * 0.5f;
        angleX += dy * 0.5f;
    }
    if (panning)
    {
        float worldPerPixel =
            (2.0f * baseViewSize / zoom) / height;

        float radX = angleX * 3.14159265f / 180.0f;
        float radY = angleY * 3.14159265f / 180.0f;

        // Camera right vector (inverse rotation)
        float rightX = cosf(radY);
        float rightY = 0.0f;
        float rightZ = sinf(radY);

        // Camera up vector (inverse rotation)
        float upX = sinf(radX) * sinf(radY);
        float upY = cosf(radX);
        float upZ = -sinf(radX) * cosf(radY);

        // Apply screen-space movement in world coordinates
        panX += worldPerPixel * (dx * rightX - dy * upX);
        panY += worldPerPixel * (dx * rightY - dy * upY);
        panZ += worldPerPixel * (dx * rightZ - dy * upZ);
    }

    lastMousePos = pos;
    Refresh();
}
void MyGLCanvas::OnMouseWheel(wxMouseEvent& event)
{
    const float zoomFactor = 1.15f;

    if (event.GetWheelRotation() > 0)
        zoom *= zoomFactor;
    else
        zoom /= zoomFactor;

    zoom = std::clamp(zoom, 0.05f, 100.0f);

    Refresh(false);
}
void MyGLCanvas::OnPaint(wxPaintEvent&) 
{
    wxPaintDC dc(this);
    SetCurrent(context);

    int width = GetSize().x;
    int height = GetSize().y;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    // =========================
    // 1. MAIN SCENE (FULL VIEW)
    // =========================
    glViewport(0, 0, width, height);

    if (height <= 0 || width <= 0)
        return;
    float ratio = static_cast<float>(width) / height;

    float viewSize = baseViewSize / zoom;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(-viewSize * ratio, viewSize * ratio, -viewSize, viewSize, -1000000.0, 1000000.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // 1. Rotate around viewport centre
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);

    // 2. Position the model relative to viewport centre
    glTranslatef(panX - targetX, panY - targetY, panZ -targetZ);

    // ---- DRAW POINTS ONLY ----
    DrawCircularPoints(points);

    glDisable(GL_DEPTH_TEST);
    // ===================================
    // 2. SMALL AXIS VIEW (BOTTOM-LEFT)
    // ===================================

    int miniSize = 120; // size of axis widget

    glViewport(10, 10, miniSize, miniSize); // bottom-left corner

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.5, 1.5, -1.5, 1.5, -10.0, 10.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Keep same rotation, NO pan, NO zoom
    glTranslatef(0, 0, -3);
    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);

    // Disable depth interference from main scene
    glClear(GL_DEPTH_BUFFER_BIT);

    // Draw axes
    glBegin(GL_LINES);

    // X axis (red)
    glColor3f(1, 0, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(1, 0, 0);

    // Y axis (green)
    glColor3f(0, 1, 0);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 1, 0);

    // Z axis (blue)
    glColor3f(0, 0, 1);
    glVertex3f(0, 0, 0);
    glVertex3f(0, 0, 1);

    glEnd();

    glFlush();
    SwapBuffers();

    // Draw point count overlay
    dc.SetTextForeground(*wxWHITE);
    dc.SetFont(wxFont(12, wxFONTFAMILY_DEFAULT,
        wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

    wxString countText = wxString::Format(
        "%zu points", points.size()
    );

    wxSize textSize = dc.GetTextExtent(countText);

    int margin = 15;

    dc.DrawText(
        countText,
        width - textSize.GetWidth() - margin,
        margin
    );
}
void MyGLCanvas::UpdateTarget()
{
    if (points.empty())
        return;

    float minX = points[0].xyz.x;
    float maxX = points[0].xyz.x;

    float minY = points[0].xyz.y;
    float maxY = points[0].xyz.y;

    float minZ = points[0].xyz.z;
    float maxZ = points[0].xyz.z;

    for (const auto& p : points)
    {
        minX = std::min<float>(minX, p.xyz.x);
        maxX = std::max<float>(maxX, p.xyz.x);
        minY = std::min<float>(minY, p.xyz.y);
        maxY = std::max<float>(maxY, p.xyz.y);
        minZ = std::min<float>(minZ, p.xyz.z);
        maxZ = std::max<float>(maxZ, p.xyz.z);
    }

    targetX = minX + (maxX - minX) * 0.5f;
    targetY = minY + (maxY - minY) * 0.5f;
    targetZ = minZ + (maxZ - minZ) * 0.5f;
}
void MyGLCanvas::FitAllPoints()
{
    if (points.empty())
        return;

    float minX = points[0].xyz.x;
    float maxX = points[0].xyz.x;

    float minY = points[0].xyz.y;
    float maxY = points[0].xyz.y;

    float minZ = points[0].xyz.z;
    float maxZ = points[0].xyz.z;

    for (const auto& p : points)
    {
        minX = std::min<float>(minX, p.xyz.x);
        maxX = std::max<float>(maxX, p.xyz.x);
        minY = std::min<float>(minY, p.xyz.y);
        maxY = std::max<float>(maxY, p.xyz.y);
        minZ = std::min<float>(minZ, p.xyz.z);
        maxZ = std::max<float>(maxZ, p.xyz.z);
    }

    // Calculate bounding dimensions
    float sizeX = maxX - minX;
    float sizeY = maxY - minY;
    float sizeZ = maxZ - minZ;

    // Calculate model centre
    targetX = minX + (sizeX) * 0.5f;
    targetY = minY + (sizeY) * 0.5f;
    targetZ = minZ + (sizeZ) * 0.5f;

    float maxExtent = std::max({ sizeX, sizeY, sizeZ });

    // Reset camera pan
    panX = 0.0f;
    panY = 0.0f;
    panZ = 0.0f;

    // Reset zoom
    zoom = 1.0f;

    // Set initial viewing scale
    baseViewSize = std::max(maxExtent * 0.7f, 1.0f);

    Refresh(false);
}
void MyGLCanvas::DrawCircularPoints(const std::vector<PointStruct>& points)
{
    constexpr float radius = 3.0f;  // Radius in pixels
    constexpr int segments = 16;

    // Get current transformation matrices and viewport
    GLdouble modelView[16];
    GLdouble projection[16];
    GLint viewport[4];

    glGetDoublev(GL_MODELVIEW_MATRIX, modelView);
    glGetDoublev(GL_PROJECTION_MATRIX, projection);
    glGetIntegerv(GL_VIEWPORT, viewport);

    struct ScreenPoint
    {
        GLdouble x, y, z;
    };

    std::vector<ScreenPoint> screenPoints;
    screenPoints.reserve(points.size());

    // Step 1: Project all 3D points into screen space
    for (const auto& p : points)
    {
        GLdouble winX, winY, winZ;

        GLboolean success = gluProject(
            p.xyz.x,
            p.xyz.y,
            p.xyz.z,
            modelView,
            projection,
            viewport,
            &winX,
            &winY,
            &winZ
        );

        // Reject points outside the depth range
        if (!success || winZ < 0.0 || winZ > 1.0)
            continue;

        if (winX < viewport[0] - radius ||
            winX > viewport[0] + viewport[2] + radius ||
            winY < viewport[1] - radius ||
            winY > viewport[1] + viewport[3] + radius)
            continue;

        screenPoints.push_back({ winX, winY, winZ });
    }

    // Step 2: Save existing OpenGL state
    GLint previousMatrixMode;
    glGetIntegerv(GL_MATRIX_MODE, &previousMatrixMode);

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_POLYGON_BIT
    );

    // Step 3: Switch to screen-space orthographic projection
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    glOrtho(
        viewport[0],
        viewport[0] + viewport[2],
        viewport[1],
        viewport[1] + viewport[3],
        -1.0,
        1.0
    );

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Disable lighting and texturing for solid-colored discs
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    // Step 4: Draw circular discs
    for (const auto& p : screenPoints)
    {
        glColor3f(1.0f, 1.0f, 0.0f);

        // Convert window depth back to the Z coordinate
        // expected by our orthographic projection
        GLdouble depth = 1.0 - 2.0 * p.z;

        glBegin(GL_TRIANGLE_FAN);

        // Circle center
        glVertex3d(p.x, p.y, depth);

        // Circle perimeter
        for (int j = 0; j <= segments; ++j)
        {
            double angle =
                (2.0 * 3.14159265358979323846 * j) / segments;

            double x = p.x + radius * cos(angle);
            double y = p.y + radius * sin(angle);

            glVertex3d(x, y, depth);
        }

        glEnd();
    }

    // Step 5: Restore original matrices
    glPopMatrix();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(previousMatrixMode);

    // Restore previous OpenGL state
    glPopAttrib();
}
