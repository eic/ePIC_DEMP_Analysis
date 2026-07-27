// Stephen JD Kay - University of York
// Stephen.Kay@york.ac.uk
// 28/03/25
// New DEMP Analysis script based upon Love's earlier work, segmented code out into functions and tried to make it more generic
// Filling routines should ideally be segmented out to an includes file such that this file is ONLY the analysis loop

using namespace ROOT::Math;

#include "TString.h"
#include "DVCS_p_Check.h"
#include "DVCS_p_Check_Hists.h"
#include "ePICStyle.C"
#include <vector>

void DVCS_p_Check(){

  gROOT->SetBatch(kTRUE);
  gROOT->ProcessLine("SetePICStyle()");
  gStyle->SetOptStat(0);
  TString FileList;
  
  cout << "Please enter a file list to process:" << endl;
  cin >> FileList;
  cout << "Attempting to process " << FileList << endl;
  if(gSystem->AccessPathName(FileList) == kTRUE){ // Check if provided file list is openable, if it isn't, exit
    cout << "File list - " << FileList << " not found." << endl;
    cout << "Check pathing and re-run" << endl;
    return;
  }
  else if(gSystem->AccessPathName(FileList) == kFALSE){
    cout << "File list - " << FileList << " found, processing." << endl;
  }

  auto ExecDate = TDatime();
  TChain *AnalysisChain = new TChain("events");
  // If simulation campaign files used, read from the file list provided earlier and process these instead
    ifstream fstream (FileList);
    string line;
    int FileCount = 0;
    while(getline(fstream, line)){
      if ( FileCount != 0 && FileCount % 100 == 0 ) {
	cout << "Added " << FileCount << " files to chain" << endl;
      }
      //if (FileCount > 10) continue; // Stop loop after 5 files, comment out to read full file
      TString tmpFile{line};
      auto RootFile = TFile::Open(tmpFile);
      if(CheckFile(tmpFile) == kFALSE) cout << "!!!!! File either missing or broken !!!!!" << endl << tmpFile << endl << "!!!!! File either missing or broken !!!!!" << endl;
      else AnalysisChain->Add(tmpFile);
      FileCount++;
    }
    cout << "All files in file list - " << FileList << " - added to chain" << endl;

  // Note, from April 2025 onwards, MCParticles and EventHeader are no longer floats, they are doubles, change if needed
  // Initialize reader
  TTreeReader tree_reader(AnalysisChain);
  // Get weight information
  TTreeReaderArray<double> weight(tree_reader, "EventHeader.weight");
  // Get Particle Information
  TTreeReaderArray<int>    PartGenStat(tree_reader, "MCParticles.generatorStatus");
  TTreeReaderArray<double>  PartMomX(tree_reader, "MCParticles.momentum.x");
  TTreeReaderArray<double>  PartMomY(tree_reader, "MCParticles.momentum.y");
  TTreeReaderArray<double>  PartMomZ(tree_reader, "MCParticles.momentum.z");
  TTreeReaderArray<int>    PartPdg(tree_reader, "MCParticles.PDG");
  TTreeReaderArray<double> PartMass(tree_reader,"MCParticles.mass");
  // Get Before Afterburned information
  TTreeReaderArray<int>    NoABPartGenStat(tree_reader, "MCParticlesHeadOnFrameNoBeamFX.generatorStatus");
  TTreeReaderArray<double>  NoABPartMomX(tree_reader, "MCParticlesHeadOnFrameNoBeamFX.momentum.x");
  TTreeReaderArray<double>  NoABPartMomY(tree_reader, "MCParticlesHeadOnFrameNoBeamFX.momentum.y");
  TTreeReaderArray<double>  NoABPartMomZ(tree_reader, "MCParticlesHeadOnFrameNoBeamFX.momentum.z");
  TTreeReaderArray<int>    NoABPartPdg(tree_reader, "MCParticlesHeadOnFrameNoBeamFX.PDG");
  TTreeReaderArray<double> NoABPartMass(tree_reader,"MCParticlesHeadOnFrameNoBeamFX.mass");
  // Get Reconstructed Track Information
  TTreeReaderArray<float> trackMomX(tree_reader,"ReconstructedChargedParticles.momentum.x");
  TTreeReaderArray<float> trackMomY(tree_reader,"ReconstructedChargedParticles.momentum.y");
  TTreeReaderArray<float> trackMomZ(tree_reader,"ReconstructedChargedParticles.momentum.z");
  TTreeReaderArray<float> trackE(tree_reader,"ReconstructedChargedParticles.energy");
  TTreeReaderArray<int>   trackPdg(tree_reader,"ReconstructedChargedParticles.PDG");
  TTreeReaderArray<float> trackMass(tree_reader,"ReconstructedChargedParticles.mass");
  TTreeReaderArray<float> trackCharge(tree_reader,"ReconstructedChargedParticles.charge");
  // Get Associations Between MCParticles and Reconstructed(Charged)Particles
  TTreeReaderArray<int> Rec_Assoc(tree_reader, "_ReconstructedParticleAssociations_rec.index");
  TTreeReaderArray<int> Sim_Assoc(tree_reader, "_ReconstructedParticleAssociations_sim.index");
  TTreeReaderArray<int> ChargedRec_Assoc(tree_reader, "_ReconstructedChargedParticleAssociations_rec.index");
  TTreeReaderArray<int> ChargedSim_Assoc(tree_reader, "_ReconstructedChargedParticleAssociations_sim.index");
  TTreeReaderArray<float> RCTSCP_MomX(tree_reader, "ReconstructedTruthSeededChargedParticles.momentum.x");
  TTreeReaderArray<float> RCTSCP_MomY(tree_reader, "ReconstructedTruthSeededChargedParticles.momentum.y");
  TTreeReaderArray<float> RCTSCP_MomZ(tree_reader, "ReconstructedTruthSeededChargedParticles.momentum.z");
  TTreeReaderArray<float> RCTSCP_Charge(tree_reader, "ReconstructedTruthSeededChargedParticles.charge");
  TTreeReaderArray<int> RCTSCP_SimID(tree_reader, "_ReconstructedTruthSeededChargedParticleAssociations_sim.index");
  TTreeReaderArray<int> RCTSCP_RecID(tree_reader, "_ReconstructedTruthSeededChargedParticleAssociations_rec.index");
  
  TString OutDir;
  OutDir = Form("%d_%d_%d_DVCS_p_Check",ExecDate.GetDay(), ExecDate.GetMonth(), ExecDate.GetYear());
  if(gSystem->AccessPathName(OutDir) == kTRUE){
    gSystem->mkdir(OutDir);
  }
  
  TFile *ofile = TFile::Open(Form("%s/%d_%d_%d_DVCS_p_Check_hists.root", OutDir.Data(), ExecDate.GetDay(), ExecDate.GetMonth(), ExecDate.GetYear()),"RECREATE");
  DefHists();
  
  Int_t EscapeEvent = 1000;
  cout << "Processing - " << nEntries << " events" << endl;
  while(tree_reader.Next()) { // Loop over all events
    EventCounter++;
    if ( EventCounter % ( nEntries / 20 ) == 0 ) {
      cout << "Processed " << setw(4) << ceil(((1.0*EventCounter)/(1.0*nEntries))*100.0) << " % of events - " << EventCounter << endl;
    }
    // if (EventCounter > EscapeEvent){
    //    continue;
    //  }
    // Loop over reconstructed truth seeded charged particles, plot +ve charged particles
    for(unsigned int i = 0; i < RCTSCP_Charge.GetSize(); i++){
      Vec_tmp.SetXYZ(RCTSCP_MomX[i], RCTSCP_MomY[i], RCTSCP_MomZ[i]);
      FillHist1D("h1_RCTSCP_eta", Vec_tmp.eta());
      if(RCTSCP_Charge[i] == 1){ // If track looks like a good scattered electron track, assign it
	// Add loop on using/matching cluster information
	FillHist1D("h1_Q1_eta", Vec_tmp.eta());
      }
    } // End loop over charged particles
  } // End of event while loop

  ofile->Write(); // Write histograms to file
  ofile->Close(); // Close output file
}
