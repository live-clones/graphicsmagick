#include <iostream>
#include <string>
#include <vector>

#include <Magick++.h>


int main(int argc,char **argv) {
  Magick::InitializeMagick(argc > 0 ? argv[0] : nullptr);

  std::vector<Magick::CoderInfo> coders;
  // Require coder to be readable.
  coderInfoList(&coders, Magick::CoderInfo::TrueMatch);

  // These are coders we skip generating a fuzzer for because they
  // don't add value. Most of these are excluded because they're not
  // real image formats, they just use the image's file name.
  std::vector<std::string> excludedCoders;
  excludedCoders.push_back("GRADIENT");
  excludedCoders.push_back("IDENTITY");
  excludedCoders.push_back("IMAGE");
  excludedCoders.push_back("LABEL");
  excludedCoders.push_back("MPC");
  excludedCoders.push_back("NULL");
  excludedCoders.push_back("PATTERN");
  excludedCoders.push_back("PLASMA");
  excludedCoders.push_back("PREVIEW");
  excludedCoders.push_back("SHTML");
  excludedCoders.push_back("STEGANO");
  excludedCoders.push_back("TILE");
  excludedCoders.push_back("VID");
  excludedCoders.push_back("XC");

  // Formats which are simple aliases for (or close enough to be
  // treated as) the same thing (e.g. "TIF" vs "TIFF")
  excludedCoders.push_back("BIE");    // Same as JBIG
  excludedCoders.push_back("CACHE");  // Same as MPC
  excludedCoders.push_back("CUR");    // Similar to ICON
  excludedCoders.push_back("EPSF");   // Similar to EPS
  excludedCoders.push_back("EPSI");   // Similar to EPS
  excludedCoders.push_back("EPT2");   // Similar to EPT
  excludedCoders.push_back("EPT3");   // Similar to EPT
  excludedCoders.push_back("GIF87");  // Same as GIF
  excludedCoders.push_back("ICB");    // Same as TGA
  excludedCoders.push_back("ICM");    // Same as ICC
  excludedCoders.push_back("ICO");    // Same as ICON
  excludedCoders.push_back("ICO");    // Same as ICON
  excludedCoders.push_back("JBG");    // Same as JBIG
  excludedCoders.push_back("JPG");    // Same as JPEG
  excludedCoders.push_back("PCDS");   // Similar to PCD
  excludedCoders.push_back("PCT");    // Same as PICT
  excludedCoders.push_back("PNG00");  // Specialization of PNG
  excludedCoders.push_back("PNG24");  // Specialization of PNG
  excludedCoders.push_back("PNG32");  // Specialization of PNG
  excludedCoders.push_back("PNG48");  // Specialization of PNG
  excludedCoders.push_back("PNG64");  // Specialization of PNG
  excludedCoders.push_back("PNG8");   // Specialization of PNG
  excludedCoders.push_back("PTIF");   // Special TIFF writer
  excludedCoders.push_back("RAS");    // Same as SUN
  excludedCoders.push_back("SVGZ");   // Similar to SVG
  excludedCoders.push_back("VDA");    // Same as TGA
  excludedCoders.push_back("VST");    // Same as TGA
  excludedCoders.push_back("WBM");    // Same as WBMP
  excludedCoders.push_back("WBP");    // Same as WBMP
  excludedCoders.push_back("XV");     // Same as VIFF

  // Format names depending on an external 'dcraw' program.
  // See dcraw_formats in coders/dcraw.c
  excludedCoders.push_back("3FR");
  excludedCoders.push_back("ARW");
  excludedCoders.push_back("CR2");
  excludedCoders.push_back("CRW");
  excludedCoders.push_back("DCR");
  excludedCoders.push_back("DNG");
  excludedCoders.push_back("ERF");
  excludedCoders.push_back("K25");
  excludedCoders.push_back("KDC");
  excludedCoders.push_back("MEF");
  excludedCoders.push_back("MRW");
  excludedCoders.push_back("NEF");
  excludedCoders.push_back("ORF");
  excludedCoders.push_back("PEF");
  excludedCoders.push_back("RAF");
  excludedCoders.push_back("SR2");
  excludedCoders.push_back("SRF");
  excludedCoders.push_back("X3F");

  for (auto it = coders.begin(); it != coders.end(); it++) {
    if (std::find(excludedCoders.begin(), excludedCoders.end(), (*it).name()) != excludedCoders.end()) {
      continue;
    }

    std::cout << ((*it).isWritable() ? "+" : "-") << (*it).name() << std::endl;
  }
}
