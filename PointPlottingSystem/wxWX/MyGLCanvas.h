
#ifndef __MYGLCANVAS__
#define __MYGLCANVAS__

#include <wx/wx.h>
#include <wx/glcanvas.h>

#include "PointStruct.h"

class MyGLCanvas : public wxGLCanvas {
public:
    MyGLCanvas(wxWindow* parent);

    void AddPoint(float x, float y, float z, float r = 1.0f, float g = 1.0f, float b = 0.0f);
    void OnMouseDown(wxMouseEvent& event);
    void OnMouseUp(wxMouseEvent& event);

    void OnRightDown(wxMouseEvent& event);

    void OnRightUp(wxMouseEvent& event);
    void OnMouseMove(wxMouseEvent& event);
    void OnMouseWheel(wxMouseEvent& event);

    void FitAllPoints();
    void DeleteAllPoints();
private:
    wxGLContext context;
    std::vector<PointStruct> points;

    void OnPaint(wxPaintEvent&);
    void UpdateTarget();
    void DrawCircularPoints(const std::vector<PointStruct>& points);

    float angleX = 20.0f;
    float angleY = 30.0f;
    float zoom = 10.0f;

    float panX = 0.0f;
    float panY = 0.0f;
    float panZ = 0.0f;

    bool rotating = false;
    bool panning = false;

    float baseViewSize = 100.0f;

    float targetX = 0.0f;
    float targetY = 0.0f;
    float targetZ = 0.0f;

    wxPoint lastMousePos;
    wxDECLARE_EVENT_TABLE();
};

#endif