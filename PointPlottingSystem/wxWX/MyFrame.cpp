#include "MyFrame.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

MyFrame::MyFrame() : wxFrame(NULL, wxID_ANY, "3D Plotter", wxDefaultPosition, wxSize(800, 600)) {

	wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

	// Left panel (controls)
	wxPanel* panel = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(100, 100));
	wxBoxSizer* panelsizer = new wxBoxSizer(wxVERTICAL);

	//XYZ Coordinate controls
	wxBoxSizer* xyzbox = new wxBoxSizer(wxHORIZONTAL);

	xInput = new wxTextCtrl(panel, wxID_ANY, "1.0");
	yInput = new wxTextCtrl(panel, wxID_ANY, "1.0");
	zInput = new wxTextCtrl(panel, wxID_ANY, "0.0");

	wxButton* plotbtn = new wxButton(panel, wxID_ANY, "Plot Point");

	xyzbox->Add(new wxStaticText(panel, wxID_ANY, "X:"), 0);
	xyzbox->Add(xInput, 0);
	xyzbox->Add(new wxStaticText(panel, wxID_ANY, "Y:"), 0);
	xyzbox->Add(yInput, 0);
	xyzbox->Add(new wxStaticText(panel, wxID_ANY, "Z:"), 0);
	xyzbox->Add(zInput, 0);
	xyzbox->Add(plotbtn, 0, wxLEFT, 10);

	wxBoxSizer* rgbbox = new wxBoxSizer(wxHORIZONTAL);

	rInput = new wxTextCtrl(panel, wxID_ANY, "1.0");
	gInput = new wxTextCtrl(panel, wxID_ANY, "1.0");
	bInput = new wxTextCtrl(panel, wxID_ANY, "0.0");

	rgbbox->Add(new wxStaticText(panel, wxID_ANY, "R:"), 0);
	rgbbox->Add(rInput, 0);
	rgbbox->Add(new wxStaticText(panel, wxID_ANY, "G:"), 0);
	rgbbox->Add(gInput, 0);
	rgbbox->Add(new wxStaticText(panel, wxID_ANY, "B:"), 0);
	rgbbox->Add(bInput, 0);

	wxBoxSizer* csv = new wxBoxSizer(wxHORIZONTAL);

	csvinput = new wxTextCtrl(panel, wxID_ANY);

	wxButton* readbtn = new wxButton(panel, wxID_ANY, "Read Points");
	wxButton* refitButton = new wxButton(panel, wxID_ANY, "ReFit");
	wxButton* deleteAllButton = new wxButton(panel, wxID_ANY, "Delete All");

	csv->Add(new wxStaticText(panel, wxID_ANY, "CSV:"), 0);
	csv->Add(csvinput, 0, wxEXPAND);
	csv->Add(readbtn, 0, wxLEFT, 10);
	csv->Add(refitButton, 0, wxLEFT, 10);
	csv->Add(deleteAllButton, 0, wxLEFT, 10);

	panelsizer->Add(xyzbox, 0, wxTOP, 5);
	panelsizer->Add(rgbbox, 0, wxTOP, 5);
	panelsizer->Add(csv, 0, wxTOP, 5);

	panel->SetSizer(panelsizer);

	// OpenGL canvas
	canvas = new MyGLCanvas(this);

	mainSizer->Add(canvas, 1, wxEXPAND);
	mainSizer->Add(panel, 0, wxEXPAND | wxALL, 10);

	SetSizer(mainSizer);

	// Button event
	plotbtn->Bind(wxEVT_BUTTON, &MyFrame::OnAddPoint, this);
	readbtn->Bind(wxEVT_BUTTON, &MyFrame::OnReadCSVAndAddPoints, this);
	refitButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { canvas->FitAllPoints();});
	deleteAllButton->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { canvas->DeleteAllPoints();});
}

void MyFrame::OnAddPoint(wxCommandEvent&) {
	if (xInput->IsEmpty() || yInput->IsEmpty() || zInput->IsEmpty())
		return;
	float x = std::stof(xInput->GetValue().ToStdString());
	float y = std::stof(yInput->GetValue().ToStdString());
	float z = std::stof(zInput->GetValue().ToStdString());

	float r = std::stof(rInput->GetValue().ToStdString());
	float g = std::stof(gInput->GetValue().ToStdString());
	float b = std::stof(bInput->GetValue().ToStdString());

	canvas->AddPoint(x, y, z, r, g, b);
}
void MyFrame::OnReadCSVAndAddPoints(wxCommandEvent&)
{
	if (csvinput->IsEmpty())
		return;
	std::string strCSV = csvinput->GetValue().ToStdString();

	if (strCSV.empty())
		return;

	float r = std::stof(rInput->GetValue().ToStdString());
	float g = std::stof(gInput->GetValue().ToStdString());
	float b = std::stof(bInput->GetValue().ToStdString());

	std::ifstream file(strCSV);

	std::string line;

	while (std::getline(file, line))
	{
		std::stringstream ss(line);
		int ID;
		float x, y, z;
		float val;
		char comma;

		if (ss >> x >> comma >> y >> comma >> z)
		{
			canvas->AddPoint(x, y, z, r, g, b);
		}

	}

}