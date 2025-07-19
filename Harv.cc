#include <fstream>
#include <iostream>
{
    TFile *f = new TFile("output.root");

    gROOT->Reset();
    gStyle->SetOptFit(0);
    gStyle->SetLabelFont(42);
    gStyle->SetTitleFont(42);
    gStyle->SetPadLeftMargin(0.12);
    gStyle->SetPadRightMargin(0.12);
    gStyle->SetPadTopMargin(0.07);
    gStyle->SetPadBottomMargin(0.12);
    gStyle->SetPadTickX(1);
    gStyle->SetPadTickY(1);
    double TextSizeScale = 1.0;

    struct GraphAttr {
        int colour;
        int marker;
        float width;
        float size;
        int LineStyle;
        char  ModelName[100];
        char option[20];
    };

    gStyle->SetLineStyleString(11,"32 18");

    //========= drawing options for each field======================================
    GraphAttr ModelAttr[] = {
        { 8, 65, 0.1, 2.0, 1, "#gamma, 6MV", "HIST" },
        { 6, 33, 4.0, 1.5, 2,"p, distal side", "HIST same" },
    };

    TTree *t = (TTree*)f->Get("dEdz");

    double Edep_MeV, Step, Z, En;
    t->SetBranchAddress("Edep_MeV",&Edep_MeV);
    t->SetBranchAddress("Step",&Step);
    t->SetBranchAddress("Z",&Z);
    t->SetBranchAddress("En",&En);

    double a1 = t->GetMaximum("Edep_MeV");
    double a2 = t->GetMaximum("Step");
    double b = t->GetMaximum("En");
    double c = t->GetMaximum("Z");

    TH2F* hBragg = new TH2F("hBragg","Bragg Curve;X, mm; #frac{dE}{dx}, #frac{MeV}{cm}", 1000, 0, c*1.2, 1000, 0, a1/a2*1.2);
    TH2F* hBetheBloch = new TH2F("hBetheBloch","Continious Energy Loss;E, MeV; #frac{dE}{dx}, #frac{MeV}{cm}", 1000, 0, b*1.2, 1000, 0, a1/a2*1.2);

    int nentries = (int)t->GetEntries();
    for (int i=0; i<nentries; i++) {
        t->GetEntry(i);
        hBragg->Fill(Z, Edep_MeV/Step);
        hBetheBloch->Fill(En, Edep_MeV/Step);
    }

    TProfile* pBragg = hBragg->ProfileX("pBragg");
    TProfile* pBetheBloch = hBetheBloch->ProfileX("pBetheBloch");

    TCanvas *x = new TCanvas("x", "x", 960, 720);
    pBragg->GetYaxis()->SetTickLength(0.02);
    pBragg->GetYaxis()->SetNdivisions(505);
    pBragg->GetXaxis()->CenterTitle();
    pBragg->GetYaxis()->CenterTitle();
    pBragg->GetYaxis()->SetTitle("#frac{dE}{dx}, #frac{MeV}{cm}");
    pBragg->GetXaxis()->SetTitle("x, mm");
    pBragg->GetYaxis()->SetTitleSize(0.045*TextSizeScale);
    pBragg->GetYaxis()->SetTitleOffset(1.2);
    pBragg->GetXaxis()->SetTitleSize(0.045*TextSizeScale);
    pBragg->GetXaxis()->SetTitleOffset(1.0);
    pBragg->GetYaxis()->SetLabelSize(0.04*TextSizeScale);
    pBragg->GetXaxis()->SetLabelSize(0.04*TextSizeScale);
    pBragg->GetYaxis()->SetLabelFont(42);
    pBragg->GetYaxis()->SetTitleFont(42);
    pBragg->GetXaxis()->SetTitleFont(42);
    pBragg->SetLineColor(8);
    pBragg->SetLineWidth(2);
    pBragg->SetLineStyle(1);
    pBragg->SetMarkerStyle(1);
    pBragg->SetMarkerSize(0);
    pBragg->Draw("hist");

    TCanvas *y = new TCanvas("y", "y", 960, 720);
    pBetheBloch->GetYaxis()->SetTickLength(0.02);
    pBetheBloch->GetYaxis()->SetNdivisions(505);
    pBetheBloch->GetXaxis()->CenterTitle();
    pBetheBloch->GetYaxis()->CenterTitle();
    pBetheBloch->GetYaxis()->SetTitle("#frac{dE}{dx}, #frac{MeV}{cm}");
    pBetheBloch->GetXaxis()->SetTitle("E, MeV");
    pBetheBloch->GetYaxis()->SetTitleSize(0.045*TextSizeScale);
    pBetheBloch->GetYaxis()->SetTitleOffset(1.2);
    pBetheBloch->GetXaxis()->SetTitleSize(0.045*TextSizeScale);
    pBetheBloch->GetXaxis()->SetTitleOffset(1.0);
    pBetheBloch->GetYaxis()->SetLabelSize(0.04*TextSizeScale);
    pBetheBloch->GetXaxis()->SetLabelSize(0.04*TextSizeScale);
    pBetheBloch->GetYaxis()->SetLabelFont(42);
    pBetheBloch->GetYaxis()->SetTitleFont(42);
    pBetheBloch->GetXaxis()->SetTitleFont(42);
    pBetheBloch->SetLineColor(8);
    pBetheBloch->SetLineWidth(2);
    pBetheBloch->SetLineStyle(1);
    pBetheBloch->SetMarkerStyle(1);
    pBetheBloch->SetMarkerSize(0);
    pBetheBloch->Draw("hist");

  /*  std::ofstream outFile("ContiniousEnergyLoss.ascii");
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open file " << std::endl;
    } else {
        int Nbins = pBetheBloch->GetNbinsX();
        outFile << std::fixed << std::setprecision(3);
        for (int i = 1; i <= Nbins; i++) {
            double edge1 = pBetheBloch->GetXaxis()->GetBinLowEdge(i);
            double edge2 = pBetheBloch->GetXaxis()->GetBinUpEdge(i);
            double content = pBetheBloch->GetBinContent(i);
            if (edge2 <= b){
                outFile << edge1 << "\t" << edge2 << "\t" << content << std::endl;}
        }
        outFile.close();
        std::cout << "Graph data successfully written to " << std::endl;
    }*/

}
