// Stephen JD Kay - University of York
// Stephen.Kay@york.ac.uk
// 28/03/25
// Header file for new DEMP Analysis script

int nEntries = 0;
int EventCounter = 0;

//Defining the four vectors
RotationY rot; // initialized rotation vector
rot.SetAngle(0.025);

XYZVector Vec_tmp;

double neutMass = 0.93965420;
double eMass = 0.000510998950; //electron beam
double pMass = 0.93827208816; // proton beam
double PartE, NoABPartE; // Energy of the MC particles
double ClusE, eSc_P, EpRatio;
int eSc_Index, pi_Index, n_Index, MaxClusIndex, MaxBClusIndex;

// Check files exist, can be opened and contain a relevant tree
Bool_t CheckFiles(TString Files[3]){
  Bool_t FileCheck = kTRUE;
  for (unsigned int i = 0;  i < 3; i++){
    if (gSystem->AccessPathName(Files[i]) == kTRUE){
      FileCheck = kFALSE;
      cout << "Input file - " << Files[i] << " not found." << endl;
      cout << "Check pathing and edit input arguments/DEMP_Analysis.h as needed!" << endl;
    }
    else{ // File exists, try to open it!
      TFile *tmpfile = TFile::Open(Files[i]);
      if (tmpfile && !tmpfile->IsZombie()) {
	TTree *tmptree = (TTree*)tmpfile->Get("events");
	// Ensure the file also contains a valid tree
	if (!tmptree) {
	  cout << "Tree 'events' not found in file: " << Files[i] << endl;
	  FileCheck = kFALSE;
	}
	nEntries+=tmptree->GetEntries();
	tmpfile->Close();  // Close the file
	delete tmpfile;    // Delete the file pointer
      }
      else {
	cout << "Failed to open file: " << Files[i] <<endl;
	FileCheck = kFALSE;
	if (tmpfile) {
	  tmpfile->Close();  // Close the file if it was partially opened
	  delete tmpfile;    // Delete the file pointer
	}
      }
    }
  }
  return FileCheck;
}

// Add details for an ePIC plot
void ePIC_Plot(Double_t TextXPos, Double_t TextYPos, Double_t LogoXPos, Double_t LogoYPos, TString BeamE){
  TLatex Text_com;
  Text_com.SetTextSize(0.04);
  Text_com.SetTextFont(42);
  Text_com.SetTextAlign(13);  //align at top
  Text_com.DrawLatexNDC(TextXPos,TextYPos-0.04,Form("e+p, %s(e)x%s(p)", ((TObjString *)((BeamE.Tokenize("on"))->At(0)))->String().Data(), ((TObjString *)((BeamE.Tokenize("on"))->At(1)))->String().Data()));
  Text_com.DrawLatexNDC(TextXPos,TextYPos-0.08,"25.12.0 Campaign");
  Text_com.DrawLatexNDC(TextXPos,TextYPos-0.12,"DEMPgen 1.2.4");
  Text_com.DrawLatexNDC(TextXPos,TextYPos-0.16,"DEMP ep#rightarrow e'n#pi^{+}");
  TLatex Text_ePIC;
  Text_ePIC.SetTextSize(0.04);
  Text_ePIC.SetTextFont(62);
  Text_ePIC.DrawLatexNDC(TextXPos,TextYPos,"ePIC Performance");  // performance plot
  //Text_ePIC.DrawLatexNDC(.15,.88,"ePIC Internal");  // for internal use only
  //Text_ePIC.DrawLatexNDC(.15,.88,"ePIC Preliminary"); // preliminary released version
  //Text_ePIC.DrawLatexNDC(.15,.88,"ePIC Work in Progress"); // work in progress to be shown outside
  //Text_ePIC.DrawLatexNDC(.15,.88,"ePIC"); // final published version
  // ===== Add ePIC logo to the figure if desired ======
  TImage *logo = TImage::Open("EPIC-logo_black_small.png");
  TPad *pad2 = new TPad("pad2", "Pad 2", LogoXPos, LogoYPos, LogoXPos + 0.13, LogoYPos + 0.13); // Create a new pad and then draw the image in it
  pad2->Draw();
  pad2->cd(); // Enter the new pad
  logo->Draw();
}

// Check files exist, can be opened and contain a relevant tree
Bool_t CheckFile(TString File){
  Bool_t FileCheck = kTRUE;
  if (gSystem->AccessPathName(File) == kTRUE){
    FileCheck = kFALSE;
    cout << "Input file - " << File << " not found." << endl;
    cout << "Check pathing and edit input arguments/DEMP_Analysis.h as needed!" << endl;
  }
  else{ // File exists, try to open it!
    TFile *tmpfile = TFile::Open(File);
    if (tmpfile && !tmpfile->IsZombie()) {
      TTree *tmptree = (TTree*)tmpfile->Get("events");
      // Ensure the file also contains a valid tree
      if (!tmptree) {
	cout << "Tree 'events' not found in file: " << File << endl;
	FileCheck = kFALSE;
      }
      nEntries+=tmptree->GetEntries();
      tmpfile->Close();  // Close the file
      delete tmpfile;    // Delete the file pointer
    }
    else {
      cout << "Failed to open file: " << File <<endl;
      FileCheck = kFALSE;
      if (tmpfile) {
	tmpfile->Close();  // Close the file if it was partially opened
	delete tmpfile;    // Delete the file pointer
      }
    }
  }
  return FileCheck;
}

TGraphErrors* extractResolution(TH2D* twoDHisto){
  int num_bins  = twoDHisto->GetNbinsX();
  double xBinWidth = twoDHisto->GetXaxis()->GetBinWidth(1);
  double xMin = twoDHisto->GetXaxis()->GetBinCenter(1) - xBinWidth*0.5;
  double xMax = twoDHisto->GetXaxis()->GetBinCenter(num_bins) + xBinWidth*0.5;
  std::vector<double> x_vals;
  std::vector<double> xerr_vals;
  std::vector<double> y_vals;
  std::vector<double> yerr_vals;
  TH1D* tmp;
  double rmsReso = 0.0;
  double rmsErr = 0.0;
  for(int bin = 1; bin < num_bins+1; bin++){
    rmsReso = 0.0;
    tmp = (TH1D*)twoDHisto->ProjectionY("tmp_proj", bin, bin+1);
    //TF1 * func = new TF1("fitFunc", "gaus", -1.0, 1.0);
    //tmp->Fit(func);
    //rmsReso = func->GetParameter(2);
    //rmsErr  = func->GetParError(2);
    // if(rmsErr > rmsReso){
    rmsReso = tmp->GetRMS();
    rmsErr  = tmp->GetRMSError();
    //}
    x_vals.push_back(twoDHisto->GetXaxis()->GetBinCenter(bin));
    xerr_vals.push_back(xBinWidth*0.5);
    y_vals.push_back(rmsReso);
    yerr_vals.push_back(rmsErr);
    //delete func;
  }
  TGraphErrors* finalResoGraph = new TGraphErrors(num_bins, x_vals.data(), y_vals.data(), xerr_vals.data(), yerr_vals.data());
  return finalResoGraph;
}
