// Stephen JD Kay - University of York
// Stephen.Kay@york.ac.uk
// 28/03/25
// Header file for new DEMP Analysis script, this contains histogram definitions and filling functions

void DefHists(){
  TH1D* h1_RCTSCP_eta = new TH1D("h1_RCTSCP_eta", "#eta, all Rec TSCP; #eta; Counts/0.1 bin", 200, -10, 10);
  TH1D* h1_Q1_eta = new TH1D("h1_Q1_eta", " #eta, Rec TSCP Q = 1; #eta; Counts/0.1 bin", 200, -10, 10);
}

// Histogram filling functions, avoids needing histograms defined in main file. Additionally, makes it so the main code doesn't actually care if the histogram is defined or not. If it doesn't exist, nothing happens
void FillHist1D(TString Histname, Double_t Value){
  if(gDirectory->FindObject(Histname) != 0){ // Check histogram exists, if it does, fill it
    ((TH1D*)gDirectory->FindObject(Histname))->Fill(Value);
  }
}

void FillHist1D(TString Histname, Double_t Value, Double_t W){
  if(gDirectory->FindObject(Histname) != 0){ // Check histogram exists, if it does, fill it
    ((TH1D*)gDirectory->FindObject(Histname))->Fill(Value, W);
    //((TH1D*)gDirectory->FindObject(Histname))->Fill(Value);
  }
}

void FillHist2D(TString Histname, Double_t Value, Double_t Value2){
  if(gDirectory->FindObject(Histname) != 0){ // Check histogram exists, if it does, fill it
    ((TH2D*)gDirectory->FindObject(Histname))->Fill(Value, Value2);
  }
}
void FillHist2D(TString Histname, Double_t Value, Double_t Value2, Double_t W){
  if(gDirectory->FindObject(Histname) != 0){ // Check histogram exists, if it does, fill it
    ((TH2D*)gDirectory->FindObject(Histname))->Fill(Value, Value2, W);
    //((TH2D*)gDirectory->FindObject(Histname))->Fill(Value, Value2);
  }
}
void DivideHists1D(TString ResHistname, TString Histname1, TString Histname2){
  if(gDirectory->FindObject(ResHistname) != 0 && gDirectory->FindObject(Histname1) != 0 && gDirectory->FindObject(Histname2) != 0){ // Check histograms exist, if they do, do our division
    ((TH1D*)gDirectory->FindObject(ResHistname))->Divide(((TH1D*)gDirectory->FindObject(Histname1)), ((TH1D*)gDirectory->FindObject(Histname2)), 1, 1, "b");
  }
  else{
    cerr << "Warning, tried to divide " << Histname1 << " by " << Histname2 << " to make " << ResHistname << " ,but one of these doesn't exist, check input histogram name strings or directory" << endl;
  }
}
void DivideHists2D(TString ResHistname, TString Histname1, TString Histname2){
  if(gDirectory->FindObject(ResHistname) != 0 && gDirectory->FindObject(Histname1) != 0 && gDirectory->FindObject(Histname2) != 0){ // Check histograms exist, if they do, do our division
    ((TH2D*)gDirectory->FindObject(ResHistname))->Divide(((TH2D*)gDirectory->FindObject(Histname1)), ((TH2D*)gDirectory->FindObject(Histname2)), 1, 1, "b");
  }
  else{
    cerr << "Warning, tried to divide " << Histname1 << " by " << Histname2 << " to make " << ResHistname << " ,but one of these doesn't exist, check input histogram name strings or directory" << endl;
  }
}
