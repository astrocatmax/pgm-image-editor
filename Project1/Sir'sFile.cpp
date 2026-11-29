#include <iostream>
#include<fstream>
#include<string>
#include<vector>
#include<cmath>
#include "menu.h"

using namespace std;

void swap(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

void sortVector(vector<int>& A, int size)
{
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size - 1; j++)
            if (A[j + 1] < A[j])
                swap(A[j + 1], A[j]);
}



struct ImageV {
    vector < vector<int>> ImageData;
    int Columns, Rows, MaxGray;
    string ImageFile;
    string Comment;
    bool ImageLoaded;
    bool ImageModified;

    int loadImage(string ImageName) {
        // Try to open the file for reading data
        ifstream FCIN(ImageName);
        if (!FCIN.is_open())
            return -1;

        string MagicNumber;
        // Read Magic Number and check format
        getline(FCIN, MagicNumber);
        if (MagicNumber != "P2") {
            FCIN.close();
            return -2;
        }

        // Read and Save Existing Optional Comment
        if (FCIN.peek() == '#')
            getline(FCIN, Comment);

        //Read cols, rows and max maxGray _Create_lock_level_ information
        FCIN >> Columns >> Rows >> MaxGray;

        // Create a dynamic 2D array using vector
        ImageData = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                FCIN >> ImageData[r][c];
        // Check if entire image has been loaded
        if (FCIN.fail())
            return -3;

        FCIN.close();
        ImageFile = ImageName;
        ImageLoaded = true;
        ImageModified = false;
        return 0;
    }

    int saveImage(string FileName) {
        if (!ImageLoaded)
            return -2;
        // Open File
        ofstream FCOUT(FileName);

        if (!FCOUT.is_open())
            return -1;
        // Write Magic number, Comment, Cols, Rows and Max Gray level in the PGM file
        FCOUT << "P2\n# Image created by a C++ program\n"
            << Columns << " " << Rows << endl << MaxGray << endl;
        //Write Data in Files
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++)
                FCOUT << ImageData[r][c] << " ";
            FCOUT << endl;
        }
        //Close File
        FCOUT.close();
        ImageModified = false;
        return 0;
    }

    int saveImage() {
        //Default Save Image: Overwrite the Source File
        return saveImage(ImageFile);
    }

    // A Useful function to check if the given row and coluns are within range

    bool InRange(int r, int c) {
        if (0 <= r && r < Rows && 0 <= c && c < Columns)
            return true;
        return false;
    }

    void Negative() {
        // Compute Negative of the image
        // i.e. reverse intensity level 
        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++) 
                ImageData[r][c] = MaxGray - ImageData[r][c];
        return;
    }

    void ChangeB(double Mul = 1, int Add = 0) {
        // Change brightness intensity using a multiplicative and additive Factor
        // so new value is Mul * Old Value  + Add
        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
            {
                ImageData[r][c] = Mul * ImageData[r][c] + Add;

                if (ImageData[r][c] < 0)
                    ImageData[r][c] = 0;
                else if (ImageData[r][c] > MaxGray)
                    ImageData[r][c] = MaxGray;
            }

        return;
    }

    void RotateFull(double theta) {
        // Rotate the entire image using inverse mapping 
        // Make sure the entire image remains within the view after rotation
        theta = theta * 3.1415 / 180;
        double ct = cos(theta);
        double st = sin(theta);

        double cenR = (Rows - 1) / 2.0;
        double cenC = (Columns - 1) / 2.0;

        int NRows = abs(Rows * ct) + abs(Columns * st);
        int NColumns = abs(Rows * st) + abs(Columns * ct);

        vector<vector<int>> I = vector<vector<int>>(NRows, vector<int>(NColumns));

        for (int r = 0; r < NRows; r++)
            for (int c = 0; c < NColumns; c++)
            {
                double midR = r - (NRows - 1) / 2.0;
                double midC = c - (NColumns - 1) / 2.0;

                int Orow = midR * ct + midC * st + cenR;
                int Ocol = -midR * st + midC * ct + cenC;

                if (InRange(Orow,Ocol))
                    I[r][c] = ImageData[Orow][Ocol];
            }
        ImageData = I;
        Rows = NRows;
        Columns = NColumns;
    }

    void RotateClip(double theta) {
        // Rotate the entire image using inverse mapping 
        // Clip the image if not in range

        theta = -3.1415 / 180 * theta;
        double ct = cos(theta);
        double st = sin(theta);

        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                int nr = r * ct - c * st;
                int nc = r * st + c * ct;
                if (InRange(nr, nc))
                    I[r][c] = ImageData[nr][nc];
            }
        }
        ImageData = I;
        return;
    }

    void StretchContrast() {
        // In linear contrast streatching the new intensity value is computed using fornula
        // MaxGray * (OldValue - MinVlaue)/(MaxValue - MinValue)
        //MinValue/MaxValue is overall minimum/maximum value in the entire image

        int minValue = ImageData[0][0], maxValue = ImageData[0][0];
        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                if (ImageData[r][c] > maxValue)
                    maxValue = ImageData[r][c];
                else if (ImageData[r][c] < minValue)
                    minValue = ImageData[r][c];

        if (maxValue == minValue)
            return;

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                ImageData[r][c] = MaxGray * (float)(ImageData[r][c] - minValue) / (maxValue - minValue);

        return;
    }

    void VFlip() {
        // Filp the image so that new image is reflection in the y-axis (columns) direction
        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns/2; c++)
                swap(ImageData[r][c], ImageData[r][Columns - c - 1]);

    }

    void HFlip() {
        // Filp the image so that new image is reflection in the x-axis (rows) direction
        for (int r = 0; r < Rows/2; r++)
            for (int c = 0; c < Columns; c++)
                swap(ImageData[r][c], ImageData[Rows - r - 1][c]);

        return;
    }

    void Crop(int TR, int TC, int BR, int BC) {
        // modify the image data so that it is croped part of the image
        Columns = BC - TC + 1;
        Rows = BR - TR + 1;

        for (int r = 0, i = TR; r < Rows; r++, i++)
            for (int c = 0, j = TC; c < Columns; c++, j++) {
                ImageData[r][c] = ImageData[i][j];
            }

        return;

    }

    void Scale(double Ratio) {
        // Calculate new rows and columns and call the resize function

        Rows = Ratio * Rows, Columns = Ratio * Columns;

        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                I[r][c] = ImageData[r / Ratio][c / Ratio];

        ImageData = I;
        return;
    }

    void Resize(int NR, int NC) { //MADE BY SIR ALREADY
        // Resize the image so that it has given number of rows (NR) and columns(NC)   
        // Using the reverse mapping from the target image to source

        double RRatio = Rows / (double)NR, CRatio = Columns / (double)NC;

        vector<vector<int>> I = vector<vector<int>>(NR, vector<int>(NC));

        for (int r = 0; r < NR; r++)
            for (int c = 0; c < NC; c++) {
                int R = r * RRatio, C = c * CRatio;
                if (InRange(R, C))
                    I[r][c] = ImageData[R][C];
            }

        ImageData = I;
        Rows = NR;
        Columns = NC;
        return;
    }

    void Threshold(int T) {
        // Apply a threshold so that intensity value greater than threshold 
        // is set to MaxGray and intensity less than or equal to threshold becoms 0
        // i.e. Image becomes binary (Two intensity levels only)
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                if (ImageData[r][c] > T)
                    ImageData[r][c] = MaxGray;
                else
                    ImageData[r][c] = 0;
            }
        }

        return;
    }

    void IntensityClip(int LowRange, int HighRange) {
        // For the entire image the intensity greate than HighRange is set to HighRange
        //and the intensity less than lowRange is set to LowRange
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++) {
                if (ImageData[r][c] > HighRange)
                    ImageData[r][c] = HighRange;
                else if(ImageData[r][c] < LowRange)
                    ImageData[r][c] = LowRange;
            }
        }

        return;
    }

    void MedianFilter(int size) {
        //Every intensity value is replaced with the median
        //value of intensities within a neighborhood of spesified size

        vector<int> Filter = vector<int>(size*size);
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++) 
        {
            for (int c = 0; c < Columns; c++) 
            {
                int index = 0;

                for(int i = r - size/2; i <= r + size/2; i++)
                    for (int j = c - size / 2; j <= c + size / 2; j++)
                    {
                        if (InRange(i,j))
                        {
                            Filter[index] = ImageData[i][j];
                            index++;
                        }
                    }

                sortVector(Filter, index);
                I[r][c] = Filter[index / 2];
            }
        }

        ImageData = I;
    }

    void MaxFilter(int size) {
        //Every intensity value is replaced with the maximum
        //value within a neighborhood of spesified size

        vector<int> Filter = vector<int>(size * size);
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
        {
            for (int c = 0; c < Columns; c++)
            {
                int index = 0;

                for (int i = r - size / 2; i <= r + size / 2; i++)
                    for (int j = c - size / 2; j <= c + size / 2; j++)
                    {
                        if (InRange(i, j))
                        {
                            Filter[index] = ImageData[i][j];
                            index++;
                        }
                    }

                sortVector(Filter, index);
                I[r][c] = Filter[index - 1];
            }
        }

        ImageData = I;

    }

    void MinFilter(int size) {
        //Every intensity value is replaced with the minimum
        //value within the neighborhood of spesified size
        vector<int> Filter = vector<int>(size * size);
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
        {
            for (int c = 0; c < Columns; c++)
            {
                int index = 0;

                for (int i = r - size / 2; i <= r + size / 2; i++)
                    for (int j = c - size / 2; j <= c + size / 2; j++)
                    {
                        if (InRange(i, j))
                        {
                            Filter[index] = ImageData[i][j];
                            index++;
                        }
                    }

                sortVector(Filter, index);
                I[r][c] = Filter[0];
            }
        }

        ImageData = I;
    }

    int ApplyFilter(vector<vector<double>> FilterMask, int i, int j) {
        // Apply the given special filter on this image at row i column j
        double S = 0;

        int size = FilterMask.size();
        int k = size / 2;

        for (int a = 0, r = i - k; r <= i + k; r++, a++)
            for (int b = 0, c = j - k; c <= j + k; c++, b++)
                if (InRange(r, c))
                    S += ImageData[r][c] * FilterMask[a][b];

        if (S > MaxGray)
            S = MaxGray;
        else if (S < 0)
            S = 0;

        return (int)S;
    }


    void SpatialFilter(vector<vector<double>> FilterMask) {
        // Apply the given special filter on this image

        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows;r++)
            for (int c = 0; c < Columns;c++)
                I[r][c] = ApplyFilter(FilterMask, r, c);

        ImageData = I;
    }

    void H_Cat(ImageV& Second) {
        // Concatenate the second Image to the left of this image
        int Mrows, Mcols;
        if (Rows > Second.Rows)
            Mrows = Rows;
        else
            Mrows = Second.Rows;

        Mcols = Columns + Second.Columns;

        Resize(Mrows, Columns);
        Second.Resize(Mrows, Second.Columns);

        if (Second.MaxGray > MaxGray)
            MaxGray = Second.MaxGray;           

        vector<vector<int>> I = vector<vector<int>>(Mrows, vector<int>(Mcols));

        int Res_r = 0, Res_c = 0, r = 0, c = 0;

        for (Res_r = 0, r = 0; r < Mrows; Res_r++, r++) {

                for (Res_c = 0, c = 0; Res_c < Second.Columns; Res_c++, c++)
                {
                    I[Res_r][Res_c] = Second.ImageData[r][c];
                }

                for (c = 0; c < Columns; Res_c++, c++)
                {
                    I[Res_r][Res_c] = ImageData[r][c];
                }
        }

        ImageData = I;
        Rows = Mrows;
        Columns = Mcols;
    }

    void V_Cat(ImageV& Second) {
        // Concatenate the second Image to the bottom of this image
        int Mrows, Mcols;
        if (Columns > Second.Columns)
            Mcols = Columns;
        else
            Mcols = Second.Columns;

        Mrows = Rows + Second.Rows;

        Resize(Rows, Mcols);
        Second.Resize(Second.Rows, Mcols);

        if (Second.MaxGray > MaxGray)
            MaxGray = Second.MaxGray;

        vector<vector<int>> I = vector<vector<int>>(Mrows, vector<int>(Mcols));

        int Res_r = 0, Res_c = 0, r = 0, c = 0;

        for (Res_r = 0, r = 0; r < Rows; Res_r++, r++)
            for (Res_c = 0, c = 0; c < Mcols; Res_c++, c++)
                if (Res_c < Columns)
                    I[Res_r][Res_c] = ImageData[r][c];

        for (r = 0; r < Second.Rows; Res_r++, r++)
            for (Res_c = 0, c = 0; c < Mcols; Res_c++, c++)
                if (Res_c < Second.Columns)
                    I[Res_r][Res_c] = Second.ImageData[r][c];

        ImageData = I;
        Rows = Mrows;
        Columns = Mcols;
    }

    int Blend(ImageV& Second, ImageV& Target, double Alpha) {
        // Blend This image and the second image and copy the result 
        // in the Target image where 0<=Alpha<=1 is a blending factor
        // In this case Target = Alpha*This image + (1-Alpha)*Second image
        // Dont forget to resize the second image to have the same size as this image
        Second.Resize(Rows, Columns);

        Target.ImageLoaded = true;
        Target.Rows = Rows;
        Target.Columns = Columns;
        Target.ImageData = ImageData;
        Target.MaxGray = MaxGray;

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
            {
                Target.ImageData[r][c] = (Alpha * ImageData[r][c]) + ((1 - Alpha) * Second.ImageData[r][c]);
                if (Target.ImageData[r][c] > MaxGray)
                    Target.ImageData[r][c] = MaxGray;
            }


        return 0;
    }

    void CrossFade(ImageV& Second, double step)//, string OutputPath = "CrossFade/") 
    {
        // This function will crossfade the this image and second image and store each image 
        // in the path specified the parameter OutputPath 
        string OutputPath = "CrossFade/";
        int total = round(1 / step);
        double Alpha = 1;

        int Mrows, Mcols;

        if (Second.Rows > Rows)
            Mrows = Second.Rows;
        else
            Mrows = Rows;

        if (Second.Columns > Columns)
            Mcols = Second.Columns;
        else
            Mcols = Columns;

        vector<vector<int>> I = vector<vector<int>>(Mrows, vector<int>(Mcols));

        ImageV intermediate;
        intermediate.MaxGray = MaxGray;
        intermediate.ImageLoaded = true;
        intermediate.Rows = Mrows;
        intermediate.Columns = Mcols;


        int i = 1;
        while (i <= total + 1) //one extra because I start from one and miss Alpha = 0
        {
            for (int r = 0; r < Mrows; r++)
                for (int c = 0; c < Mcols; c++)
                {
                    if(InRange(r,c) && Second.InRange(r,c))
                        I[r][c] = (Alpha * ImageData[r][c]) + ((1 - Alpha) * Second.ImageData[r][c]);
                    else if(InRange(r,c))
                        I[r][c] = (Alpha * ImageData[r][c]) + ((1 - Alpha) * 0);
                    else if(Second.InRange(r, c))
                        I[r][c] = (Alpha * 0) + ((1 - Alpha) * Second.ImageData[r][c]);
                    else
                        I[r][c] = 0;

                    if (I[r][c] > MaxGray)
                        I[r][c] = MaxGray;
                }

            intermediate.ImageData = I;
            if (intermediate.saveImage(OutputPath + "Img_" + to_string(i) + ".pgm") != 0) { //added from net to keep images seperate
                cout << "Error: Could not save image! Make sure folder exists.\n";
            }
            //intermediate.saveImage(OutputPath + "Img_" + to_string(i) + ".pgm");
            Alpha = Alpha - step;
            i++;
        }
    }

    void Subtract(ImageV& Second) {
        // Subtract Second Image from this image

        Second.Resize(Rows, Columns);
        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
            {
                ImageData[r][c] = ImageData[r][c] - Second.ImageData[r][c];
                if (ImageData[r][c] < 0)
                    ImageData[r][c] = 0;
            }

    }

    double Similarity(ImageV& Template) {
        //Compute similarity (cosine) between the template and this image
        double ANS = 0, dot = 0, normA = 0, normB = 0;

        Template.Resize(Rows, Columns);

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
            {
                dot += ImageData[r][c] * Template.ImageData[r][c];
                normA += ImageData[r][c] * ImageData[r][c];
                normB += Template.ImageData[r][c] * Template.ImageData[r][c];
            }

        if (normA <= 0 || normB <= 0)
            return 0.0;
        else
            ANS = dot / (sqrt(normA) * sqrt(normB));

        return ANS;
    }
    int Classify(ImageV& AVE, ImageV& Template) {
        // Write code that will classify the image as a male or female face
        // Assume that the function will be used only for a frontal mugshort
        // This function will subtract an average image from the main image
        // and then compute cosine similarity of resulting image with a reference 
        // template image of a male. The image will be classified as a male is similarity 
        // value is large enough

        AVE.Resize(Rows, Columns);
        Template.Resize(Rows, Columns);

        ImageV I;
        I.Rows = Rows;
        I.Columns = Columns;
        I.ImageData = ImageData;
        I.MaxGray = MaxGray;

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                I.ImageData[r][c] = ImageData[r][c] - AVE.ImageData[r][c];

        if (Template.Similarity(I) > 0)
            return 1;

        return 0;
    }
};


int askNeighborhood()
{
    int size;
    do {
        cout << "\nEnter neighborhood size (odd number): ";
        cin >> size;
        if (size % 2 == 0)
            cout << "\nBE THE ODD ONE OUT!";
        else if (size < 1)
            cout << "GREATER THAN 1";
    } while (size < 1 || size % 2 == 0);

    return size;
}

void loadFromUser(ImageV& I, string req)
{
    int check;
    do {
        string name;
        cout << req;
        cin >> name;
        check = I.loadImage(name);
        if (check == -1)
            cout << "\nCould not open Image\n";
        else if (check == -2)
            cout << "\nOnly P2 PGM images are supported\n";
        else if (check == -3)
            cout << "\nImage data is incomplete\n";
    } while (check != 0);
}

int main() {
    // The main function will present all the functions to the user
    // as a menu driven application

    ImageV Img, Add, Res;
    int choice = 0;

    cout << "| IMAGE MANIPULATION PROJECT |";
    loadFromUser(Img, "\nEnter Name of img(with .pgm): ");

    do {
        NestedMenu M("Menu.txt");
        choice = M.presentMenu();

        if (choice == 1)
        {
            Img.VFlip();
            Img.saveImage("Result.pgm");
        }
        else if (choice == 2)
        {
            Img.HFlip();
            Img.saveImage("Result.pgm");
        }
        else if (choice == 3)
        {
            Img.Negative();
            Img.saveImage("Result.pgm");
        }
        else if (choice == 4)
        {
            double mul;
            int plus;
            do {
                cout << "\nEnter multiplying factor (0 or more): ";
                cin >> mul;
                if (mul < 0)
                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
            } while (mul < 0);

            cout << "\nEnter value to add (can be negative): ";
            cin >> plus;

            Img.ChangeB(mul, plus);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 5)
        {
            int th;
            do {
                cout << "\nEnter Threshold (0 to 255): ";
                cin >> th;
                if (th < 0 || th > 255)
                    cout << "\nBETWEEN 0 AND 255";
            } while (th < 0 || th > 255);

            Img.Threshold(th);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 7)
        {
            Img.StretchContrast();
            Img.saveImage("Result.pgm");
        }
        else if (choice == 10)
        {
            double theta;
            do {
                cout << "\nEnter Value of theta: ";
                cin >> theta;
                if (theta < 0)
                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
            } while (theta < 0);

            bool crop;
            cout << "Want to crop or not (1/0): ";
            cin >> crop;

            if (crop)
                Img.RotateClip(-theta);
            else
                Img.RotateFull(-theta);

            Img.saveImage("Result.pgm");
        }
        else if (choice == 11)
        {
            double theta;
            do {
                cout << "\nEnter Value of theta: ";
                cin >> theta;
                if (theta < 0)
                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
            } while (theta < 0);

            bool crop;
            cout << "Want to crop or not (1/0): ";
            cin >> crop;

            if (crop)
                Img.RotateClip(theta);
            else
                Img.RotateFull(theta);

            Img.saveImage("Result.pgm");
        }
        else if (choice == 12)
        {
            double n;
            do {
                cout << "\nEnter Ratio for resizing: ";
                cin >> n;
                if (n <= 0)
                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
                else if ((int)(n * Img.Rows) > 10000 || (int)(n * Img.Columns) > 10000)
                    cout << "\nTOO BIG!";
                else if ((int)(n * Img.Rows) < 1 || (int)(n * Img.Columns) < 1)
                    cout << "\nTOO SMALL!";
            } while (n <= 0 || (int)(n * Img.Rows) > 10000 || (int)(n * Img.Columns) > 10000
                || (int)(n * Img.Rows) < 1 || (int)(n * Img.Columns) < 1);

            Img.Scale(n);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 13)
        {
            int TR, TC, BR, BC;
            cout << "\nCurrent Rows: " << Img.Rows;
            cout << "\nCurrent Columns: " << Img.Columns;

            do {
                cout << "\nEnter col then row of Top left(starting from 0): ";
                cin >> TC >> TR;
                if (TC < 0 || TR < 0 || TC >= Img.Columns || TR >= Img.Rows)
                    cout << "\nPOINT MUST BE INSIDE THE IMAGE";
            } while (TC < 0 || TR < 0 || TC >= Img.Columns || TR >= Img.Rows);

            do {
                cout << "\nEnter col then row of Right Bottom(starting from 0): ";
                cin >> BC >> BR;
                if (BC < TC || BR < TR || BC >= Img.Columns || BR >= Img.Rows)
                    cout << "\nPOINT MUST BE INSIDE THE IMAGE, BELOW AND RIGHT OF THE TOP LEFT";
            } while (BC < TC || BR < TR || BC >= Img.Columns || BR >= Img.Rows);

            Img.Crop(TR, TC, BR, BC);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 14)
        {
            loadFromUser(Add, "\nEnter other Image name to combine: ");
            Img.H_Cat(Add);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 15)
        {
            loadFromUser(Add, "\nEnter other Image name to combine: ");
            Img.V_Cat(Add);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 16)
        {
            double alpha;
            loadFromUser(Add, "\nEnter other Image name to blend: ");
            do {
                cout << "\nEnter blending factor alpha (0 to 1): ";
                cin >> alpha;
                if (alpha < 0 || alpha > 1)
                    cout << "\nBETWEEN 0 AND 1";
            } while (alpha < 0 || alpha > 1);

            Img.Blend(Add, Res, alpha);
            Res.ImageLoaded = true;
            Img = Res;
            Img.saveImage("Result.pgm");
        }
        else if (choice == 18)
        {
            Img.MedianFilter(askNeighborhood());
            Img.saveImage("Result.pgm");
        }
        else if (choice == 21)
        {
            int low, high;
            do {
                cout << "\nEnter low and high range (0 to " << Img.MaxGray << "): ";
                cin >> low >> high;
                if (low < 0 || high > Img.MaxGray || low > high)
                    cout << "\nINVALID RANGE";
            } while (low < 0 || high > Img.MaxGray || low > high);

            Img.IntensityClip(low, high);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 22)
        {
            int nr, nc;
            do {
                cout << "\nEnter new number of rows and columns: ";
                cin >> nr >> nc;
                if (nr < 1 || nc < 1)
                    cout << "\nMUST BE AT LEAST 1";
            } while (nr < 1 || nc < 1);

            Img.Resize(nr, nc);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 23)
        {
            loadFromUser(Add, "\nEnter Image name to subtract: ");
            Img.Subtract(Add);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 24)
        {
            vector<vector<double>> FilterMask = vector<vector<double>>(3, vector<double>(3));
            FilterMask[0][0] = 1.0 / 9;
            FilterMask[0][1] = 1.0 / 9;
            FilterMask[0][2] = 1.0 / 9;
            FilterMask[1][0] = 1.0 / 9;
            FilterMask[1][1] = 1.0 / 9;
            FilterMask[1][2] = 1.0 / 9;
            FilterMask[2][0] = 1.0 / 9;
            FilterMask[2][1] = 1.0 / 9;
            FilterMask[2][2] = 1.0 / 9;

            Img.SpatialFilter(FilterMask);
            Img.saveImage("Result.pgm");
        }
        else if (choice == 25)
        {
            Img.MaxFilter(askNeighborhood());
            Img.saveImage("Result.pgm");
        }
        else if (choice == 26)
        {
            Img.MinFilter(askNeighborhood());
            Img.saveImage("Result.pgm");
        }
        else if (choice == 27)
        {
            //string path;
            double step;
            loadFromUser(Add, "\nEnter Image name to fade into: ");
            do {
                cout << "\nEnter step (above 0 and up to 1): ";
                cin >> step;
                if (step <= 0 || step > 1)
                    cout << "\nINVALID STEP";
            } while (step <= 0 || step > 1);

            //cout << "\nEnter output path (0 for current folder): ";
            //cin >> path;
            //if (path == "0")
              //  path = "";

            Img.CrossFade(Add, step);//, path);
        }
        else if (choice == 28)
        {
            loadFromUser(Add, "\nEnter template Image name: ");
            cout << "\nSimilarity: " << Img.Similarity(Add) << endl;
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
        else if (choice == 29)
        {
            loadFromUser(Add, "\nEnter average Image name: ");
            loadFromUser(Res, "\nEnter male template Image name: ");

            if (Img.Classify(Add, Res) == 1)
                cout << "\nClassified as: Male" << endl;
            else
                cout << "\nClassified as: Female" << endl;

            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
        }
        else if (choice == 0)
        {
            loadFromUser(Img, "\nEnter Name of img(with .pgm): ");
        }
        else if (choice == 99)
        {
            cout << "GOODBYE!!\n\n";
        }
    } while (choice != 99);
    return 0;
}
