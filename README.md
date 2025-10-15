Here are a few scripts for processing the output from the mechanical sensor QC tests (visual inspection, metrology, and image capture).

**Visual Inspection**

First download the spreadsheet in csv format from the google sheets: File->Download->Comma separated values (.csv)
You also need to have the file FileList.txt from the metrology output. See below.

Run the script with a command like:
```
root -l -b -q datmaker.C\(\"VisualInspection-R2Aug23.csv\"\) | tail -n +3 > VI_CERN23_Data.dat
```

This is only the starting point. For every sensor which reports a defect, you need to go by hand and input the damage type and location.
You also need to link to the image on cernbox.

**Metrology**

This gets you the .dat files for upload to the ITk PD.

Download the metrology output files from cernbox.
Make sure that the date and time for the file match the time in which the test was taken, not when you downloaded the file.
(For instance, scp from eos will not give you the correct time).

Create a file called FileList.txt which has the output of ls -lt on the directory with the csv files.
ls -lt path/*.csv >> FileLost.txt

To get the bow and thickness files, run with commands like:
```
yes "" | root -l -b -q Converter.C\(\"Sep23/R3/VPA46792-W1339.csv\"\,\"23.0\",\"25.0\"\) | tail -n +4 > Sep23/R3/VPA46792-W01339_Bow_001.dat
yes "" | root -l -b -q Converter.C\(\"Sep23/R3/VPA46792-W1339.csv\"\,\"23.0\",\"25.0\"\,true\) | tail -n +4 > Sep23/R3/VPA46792-W01339_Thickness_001.dat
```

23.0 and 25.0 are the temperature and humidity. You can also input comments in the initial quotes.

More details in the comments on the Converter.C file itself.

**Image Capture**

The bash script renames the files from sequential numbering to x_y.bmp format.
It also copies some dummy images to fill out the grid.

Usage:
```
source ImageRenamer.sh path/to/files Type testmode
```

Type is R0, R2, or R3.
testmode true will just print the commands the script would otherwise run to rename and copy the files.
testmode false will actually rename the files.

jsonizer.py produces the .json files which are needed for the scripts that upload the images to the database.
It has a hard-coded "base directory" near the bottom which you can modify to match your setup.

Usage:
```
python jsonizer.py -r 0 -d VPA123456
```

-r is the shape (R0, R2, or R3).