//#include <iostream>
//#include<fstream>
//#include<string>
//#include<vector>
//#include<cmath>
//#include "menu.h"
//
//using namespace std;
//
//unsigned int temp[10000][10000];
//
//void swap(int& a, int& b)
//{
//    int t = a;
//    a = b;
//    b = t;
//}
//
//void sortArray(int arr[], int n)
//{
//    int i, j;
//    for (i = 0;i < n - 1;i++)
//    {
//        if (arr[i + 1] < arr[i])
//        {
//            swap(arr[i], arr[i + 1]);
//            i = -1;
//        }
//    }
//}
//
//int maximum(unsigned int arr[][10000], int r, int c)
//{
//    int L = arr[0][0];
//    for (int i = 0; i < r; i++)
//    {
//        for (int j = 0; j < c; j++)
//        {
//            if (arr[i][j] > L)
//                L = arr[i][j];
//        }
//    }
//
//    return L;
//}
//
//int minimum(unsigned int arr[][10000], int r, int c)
//{
//    int S = arr[0][0];
//    for (int i = 0; i < r; i++)
//    {
//        for (int j = 0; j < c; j++)
//        {
//            if (arr[i][j] < S)
//                S = arr[i][j];
//        }
//    }
//
//    return S;
//}
//
//struct Image {
//    unsigned int ImageData[10000][10000];
//    int cols, rows, maxGray;
//    string ImageFile;
//    bool imageLoaded;
//    bool imageModified;
//
//    int loadImage(string ImageName) {
//        cout << "Loading Image from " << ImageName << endl;
//        ifstream IN(ImageName);
//
//        if (!IN.is_open())
//            return -1;
//
//        cout << "Loading Image" << endl;
//
//        string MagicNumber, Comment;
//
//        getline(IN, MagicNumber);
//        getline(IN, Comment);
//
//        IN >> cols >> rows >> maxGray;
//
//        for (int r = 0; r < 10000; r++) //changed
//            for (int c = 0; c < 10000; c++)
//                if (r < rows && c < cols)
//                    IN >> ImageData[r][c];
//                else
//                    ImageData[r][c] = 0;
//
//
//        for (int r = 0; r < 10000; r++) //To make a temp arr[]
//            for (int c = 0; c < 10000; c++)
//				if (r < rows && c < cols)
//                    temp[r][c] = ImageData[r][c];
//				else
//					temp[r][c] = 0;
//
//        if (IN.fail())
//            return -2;
//
//        IN.close();
//        ImageFile = ImageName;
//        cout << ImageFile << " " << "Loaded" << endl;
//        imageLoaded = true;
//        imageModified = false;
//        return 0;
//    }
//
//    int saveImage() {
//        ofstream COUT(ImageFile);
//        if (!COUT.is_open())
//            return -1;
//        COUT << "P2\n# This is a comment\n"
//            << cols << " " << rows << endl << maxGray << endl;
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++)
//                COUT << ImageData[r][c] << " ";
//            COUT << endl;
//        }
//        cout << "Saved" << endl;
//        COUT.close();
//        imageModified = false;
//        return 0;
//    }
//
//    int saveImage(string FN) {
//
//        ofstream COUT(FN);
//        if (!COUT.is_open())
//            return -1;
//        COUT << "P2\n# This is a comment\n"
//            << cols << " " << rows << endl << maxGray << endl;
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++)
//                COUT << ImageData[r][c] << " ";
//            COUT << endl;
//        }
//        cout << "Saved" << endl;
//        COUT.close();
//        imageModified = false;
//        return 0;
//    }
//
//
//    void horizontalFlip() {
//        for (int r = 0; r < rows; r++)
//            for (int c = 0; c < cols / 2; c++)
//            {
//                int temp = ImageData[r][cols - c - 1];
//                ImageData[r][cols - c - 1] = ImageData[r][c];
//                ImageData[r][c] = temp;
//            }
//    }
//
//    void verticalFlip() {
//        for (int r = 0; r < rows / 2; r++) {
//            for (int c = 0; c < cols; c++) {
//                int temp = ImageData[rows - r - 1][c];
//                ImageData[rows - r - 1][c] = ImageData[r][c];
//                ImageData[r][c] = temp;
//            }
//        }
//        return;
//    }
//
//    void negative() {
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++) {
//                ImageData[r][c] = maxGray - ImageData[r][c];
//            }
//        }
//    }
//
//    void changeBrightness(double MF) {
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++) {
//                ImageData[r][c] = MF * ImageData[r][c];
//
//                if (ImageData[r][c] > maxGray)
//                {
//                    ImageData[r][c] = maxGray;
//                }
//            }
//        }
//    }
//
//
//    void thresholding(int Th) {
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++) {
//                if (ImageData[r][c] >= Th)
//                    ImageData[r][c] = maxGray;
//                else
//                    ImageData[r][c] = 0;
//            }
//        }
//    }
//
//    void gammaCorrection(double y) {
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++) {
//                ImageData[r][c] = pow(ImageData[r][c] / (double)maxGray, y) * (double)maxGray;
//            }
//        }
//    }
//
//    void contrastStretching() {
//        int max = maximum(ImageData, rows, cols), min = minimum(ImageData, rows, cols);
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++) {
//                ImageData[r][c] = ((ImageData[r][c] - min) / (double)(max - min)) * (double)maxGray;
//            }
//        }
//    }
//
//    void posterization(int L) {
//        double Level = maxGray / (double)L;
//        for (int r = 0; r < rows; r++) {
//            for (int c = 0; c < cols; c++) {
//                ImageData[r][c] = (ImageData[r][c] / Level);
//                ImageData[r][c] = ImageData[r][c] * Level;
//            }
//        }
//    }
//
//    void sharpness() {
//        int sum;
//
//        for (int r = 1; r < rows - 1; r++) {
//            for (int c = 1; c < cols - 1; c++) {
//
//                sum = temp[r - 1][c - 1] + temp[r - 1][c] + temp[r - 1][c + 1];
//                sum += temp[r][c - 1] + temp[r][c + 1];
//                sum += temp[r + 1][c - 1] + temp[r + 1][c] + temp[r + 1][c + 1];
//
//                sum = (9 * temp[r][c]) - sum;
//
//                if (sum > 255)
//                    sum = 255;
//                else if (sum < 0)
//                    sum = 0;
//
//                ImageData[r][c] = sum;
//            }
//        }
//    }
//
//    void rotateClockwise90()
//    {
//        swap(rows, cols);
//
//        for (int r = 0; r < rows; r++)
//        {
//            for (int c = 0; c < cols; c++)
//            {
//                ImageData[r][c] = temp[cols - c - 1][r];
//            }
//        }
//    }
//
//    void rotateAntiClockwise90()
//    {
//        swap(rows, cols);
//
//        for (int r = 0; r < rows; r++)
//        {
//            for (int c = 0; c < cols; c++)
//            {
//                ImageData[r][c] = temp[c][rows - r - 1];
//            }
//        }
//    }
//
//    void resizing(double n) {
//        rows = n * rows, cols = n * cols;
//
//        for (int r = 0; r < rows; r++)
//            for (int c = 0; c < cols; c++)
//                ImageData[r][c] = temp[(int)(r / n)][(int)(c / n)];
//    }
//
//    void cropping(int TR, int TC, int BR, int BC) { //T = top | B = Bottom | R = row | C = Column
//        cols = BC - TC + 1;
//        rows = BR - TR + 1;
//
//        for (int r = 0, i = TR; r < rows; r++, i++)
//            for (int c = 0, j = TC; c < cols; c++, j++) {
//                ImageData[r][c] = temp[i][j];
//            }
//    }
//
//    void mean() {
//        int sum;
//
//        for (int r = 1; r < rows - 1; r++)
//        {
//            for (int c = 1; c < cols - 1; c++)
//            {
//                sum = temp[r - 1][c - 1] + temp[r - 1][c] + temp[r - 1][c + 1];
//                sum += temp[r][c - 1] + temp[r][c] + temp[r][c + 1];
//                sum += temp[r + 1][c - 1] + temp[r + 1][c] + temp[r + 1][c + 1];
//
//                sum /= 9;
//
//                ImageData[r][c] = sum;
//            }
//        }
//    }
//
//    void median() {
//        int window[9], r, c;
//        for (r = 1; r < rows - 1; r++)
//            for (c = 1; c < cols - 1; c++)
//            {
//                window[0] = temp[r - 1][c - 1];
//                window[1] = temp[r - 1][c];
//                window[2] = temp[r - 1][c + 1];
//                window[3] = temp[r][c - 1];
//                window[4] = temp[r][c];
//                window[5] = temp[r][c + 1];
//                window[6] = temp[r + 1][c - 1];
//                window[7] = temp[r + 1][c];
//                window[8] = temp[r + 1][c + 1];
//
//                sortArray(window, 9);
//
//                ImageData[r][c] = window[4];
//            }
//    }
//
//    void translate(int horz, int vert)
//    {
//        int Nrows, Ncols;
//
//        for (int r = 0; r < rows; r++)
//        {
//            for (int c = 0; c < cols; c++)
//            {
//                Nrows = r + vert;
//                Ncols = c - horz;
//
//
//                if (Nrows < 0 || Ncols < 0 || Nrows >= rows || Ncols >= cols)
//                    ImageData[r][c] = 255;
//                else
//                    ImageData[r][c] = temp[Nrows][Ncols];
//            }
//        }
//    }
//
//    void emboss()
//    {
//        int sum;
//
//        for (int r = 1; r < rows - 1; r++)
//        {
//            for (int c = 1; c < cols - 1; c++)
//            {
//				sum = (-2 * temp[r - 1][c - 1]) + (-1 * temp[r - 1][c]) + (0 * temp[r - 1][c + 1]);
//				sum += (-1 * temp[r][c - 1]) + temp[r][c] + temp[r][c + 1];
//				sum += (0 * temp[r + 1][c - 1]) + temp[r + 1][c] + (2 * temp[r + 1][c + 1]);
//
//				if (sum > maxGray)
//					sum = maxGray;
//				else if (sum < 0)
//					sum = 0;
//
//                ImageData[r][c] = sum;
//            }
//        }
//    }
//};
//
//Image Img, Add, Res;
//
//void rotateClockwise(double theta) {
//    int Orow, Ocol;
//
//    theta = theta * ((22 / 7.0) / 180);
//
//    Res.rows = Img.rows;
//    Res.cols = Img.cols;
//    
//    Res.maxGray = Img.maxGray;
//
//    for (int r = 0; r < Res.rows; r++)
//        for (int c = 0; c < Res.cols; c++)
//        {
//            Orow = (r * cos(theta)) + (-c * sin(theta));
//            Ocol = (r * sin(theta)) + (c * cos(theta));
//
//            if (0 <= Orow && Orow < Res.rows && 0 <= Ocol && Ocol < Res.cols)
//                Res.ImageData[r][c] = Img.ImageData[Orow][Ocol];
//            else
//                Res.ImageData[r][c] = 0;
//        }
//}
//
//void rotateClockwiseNoCrop(double theta)
//{
//    int Orow, Ocol;
//    float midR, midC;
//
//    theta = theta * ((22 / 7.0) / 180);
//
//    Res.rows = abs(Img.rows * cos(theta)) + abs(Img.cols * sin(theta));
//    Res.cols = abs(Img.rows * sin(theta)) + abs(Img.cols * cos(theta));
//
//    Res.maxGray = Img.maxGray;
//
//    for (int r = 0; r < Res.rows; r++)
//        for (int c = 0; c < Res.cols; c++)
//        {
//            midR = r - (Res.rows - 1) / 2.0;
//            midC = c - (Res.cols - 1) / 2.0;
//
//            Orow = (midR * cos(theta)) + (-midC * sin(theta)) + (Img.rows - 1) / 2.0;
//            Ocol = (midR * sin(theta)) + (midC * cos(theta)) + (Img.cols - 1) / 2.0;
//
//            if (0 <= Orow && Orow < Img.rows && 0 <= Ocol && Ocol < Img.cols)
//                Res.ImageData[r][c] = Img.ImageData[Orow][Ocol];
//            else
//                Res.ImageData[r][c] = 0;
//        }
//}
//
//void rotateAntiClockwise(double theta) {
//    int Orow, Ocol;  //O = old
//
//    theta = theta * ((22/7.0) / 180);
//
//
//    Res.rows = Img.rows;
//    Res.cols = Img.cols;
//    Res.maxGray = Img.maxGray;
//
//
//    for (int r = 0; r < Res.rows; r++)
//        for (int c = 0; c < Res.cols; c++)
//        {
//            Orow = (r * cos(theta)) + (c * sin(theta));
//            Ocol = (-r * sin(theta)) + (c * cos(theta));
//
//            if (0 <= Orow && Orow < Res.rows && 0 <= Ocol && Ocol < Res.cols)
//                Res.ImageData[r][c] = Img.ImageData[Orow][Ocol];
//            else
//                Res.ImageData[r][c] = 0;
//        }
//
//}
//
//void rotateAntiClockwiseNoCrop(double theta) {
//    int Orow, Ocol;
//    float midR, midC;
//
//    theta = theta * ((22 / 7.0) / 180);
//
//    Res.rows = abs(Img.rows * cos(theta)) + abs(Img.cols * sin(theta));
//    Res.cols = abs(Img.rows * sin(theta)) + abs(Img.cols * cos(theta));
//
//    Res.maxGray = Img.maxGray;
//
//    for (int r = 0; r < Res.rows; r++)
//        for (int c = 0; c < Res.cols; c++)
//        {
//            midR = r - (Res.rows - 1) / 2.0;
//            midC = c - (Res.cols - 1) / 2.0;
//
//
//            Orow = (midR * cos(theta)) + (midC * sin(theta)) + (Img.rows - 1) / 2.0;
//            Ocol = (-midR * sin(theta)) + (midC * cos(theta)) + (Img.cols - 1) / 2.0;
//
//            if (0 <= Orow && Orow < Img.rows && 0 <= Ocol && Ocol < Img.cols)
//                Res.ImageData[r][c] = Img.ImageData[Orow][Ocol];
//            else
//                Res.ImageData[r][c] = 0;
//        }
//}
//
//void horizontalComb()
//{
//    int Mrows, Mcols;
//    if (Img.rows > Add.rows)
//        Mrows = Img.rows;
//    else
//        Mrows = Add.rows;
//
//    Mcols = Img.cols + Add.cols;
//
//    Res.rows = Mrows;
//    Res.cols = Mcols;
//    if (Img.maxGray > Add.maxGray)
//        Res.maxGray = Img.maxGray;
//    else
//        Res.maxGray = Add.maxGray;
//
//    int Res_r = 0, Res_c = 0, r = 0, c = 0;
//
//    for (Res_r = 0, r = 0; r < Mrows; Res_r++, r++) {
//
//        if (Res_r < Img.rows)
//            for (Res_c = 0, c = 0; Res_c < Img.cols; Res_c++, c++)
//            {
//                Res.ImageData[Res_r][Res_c] = Img.ImageData[r][c];
//            }
//        else
//            for (Res_c = 0; Res_c < Img.cols; Res_c++)
//            {
//                Res.ImageData[Res_r][Res_c] = 0;
//            }
//
//        if (Res_r < Add.rows)
//            for (c = 0; c < Add.cols; Res_c++, c++)
//            {
//                Res.ImageData[Res_r][Res_c] = Add.ImageData[r][c];
//            }
//        else
//            while (Res_c < Mcols)
//            {
//                Res.ImageData[Res_r][Res_c] = 0;
//                Res_c++;
//            }
//    }
//}
//
//void verticalComb()
//{
//    int Mrows, Mcols;
//    if (Img.cols > Add.cols)
//        Mcols = Img.cols;
//    else
//        Mcols = Add.cols;
//
//    Mrows = Img.rows + Add.rows;
//
//    Res.rows = Mrows;
//    Res.cols = Mcols;
//
//    if (Img.maxGray > Add.maxGray)
//        Res.maxGray = Img.maxGray;
//    else
//        Res.maxGray = Add.maxGray;
//
//    int Res_r = 0, Res_c = 0, r = 0, c = 0;
//
//    for (Res_r = 0, r = 0; r < Img.rows; Res_r++, r++) {
//        for (Res_c = 0, c = 0; c < Mcols; Res_c++, c++)
//            if (Res_c < Img.cols)
//                Res.ImageData[Res_r][Res_c] = Img.ImageData[r][c];
//            else
//                Res.ImageData[Res_r][Res_c] = 0;
//    }
//
//    for (r = 0; r < Add.rows; Res_r++, r++) {
//        for (Res_c = 0, c = 0; c < Mcols; Res_c++, c++)
//            if (Res_c < Add.cols)
//                Res.ImageData[Res_r][Res_c] = Add.ImageData[r][c];
//            else
//                Res.ImageData[Res_r][Res_c] = 0;
//    }
//}
//
//void weightedComb()
//{
//    int Mrows, Mcols;
//    if (Img.cols > Add.cols)
//        Mcols = Img.cols;
//    else
//        Mcols = Add.cols;
//
//
//    if (Img.rows > Add.rows)
//        Mrows = Img.rows;
//    else
//        Mrows = Add.rows;
//
//    Res.cols = Mcols;
//    Res.rows = Mrows;
//
//    if (Img.maxGray > Add.maxGray)
//        Res.maxGray = Img.maxGray;
//    else
//        Res.maxGray = Add.maxGray;
//
//    for (int r = 0; r < Mrows; r++)
//        for (int c = 0; c < Mcols; c++)
//        {
//            Res.ImageData[r][c] = Img.ImageData[r][c] + Add.ImageData[r][c];
//            if (Res.ImageData[r][c] > 255)
//                Res.ImageData[r][c] = 255;
//        }
//}
//
//
//int main() {
//    string name, add;
//    int choice = 0, check ;
//
//        cout << "| IMAGE MANIPULATION PROJECT |";
//    do{
//        cout << "\nEnter Name of img(with .pgm): ";
//        cin >> name;
//        check = Img.loadImage(name);
//        if (check == -1)
//            cout << "\nCould not open Image\n";
//    } while (check == -1);
//
//    do {
//        NestedMenu M("Menu.txt");
//        choice = M.presentMenu();
//
//        if (choice == 1)
//        {
//            Img.horizontalFlip();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 2)
//        {
//            Img.verticalFlip();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 3)
//        {
//            Img.negative();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 4)
//        {
//            double bright;
//            do {
//                cout << "\nEnter Bright for Brightness Scaling (dont go above 5.0 to see meanigful change): ";
//                cin >> bright;
//                if (bright < 0)
//                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
//            } while (bright < 0);
//
//            Img.changeBrightness(bright);
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 5)
//        {
//            int th;
//            do {
//                cout << "\nEnter Threshold (0 to 255): ";
//                cin >> th;
//				if (th < 0 || th > 255)
//					cout << "\nBETWEEN 0 AND 255";
//			} while (th < 0 || th > 255);
//
//            Img.thresholding(th);
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 6)
//        {
//            double gamma;
//            do {
//                cout << "\nEnter Gamma value (bright below 1.0 and dark above 1.0): ";
//                cin >> gamma;
//                if (gamma < 0)
//                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
//            } while (gamma < 0);
//
//            Img.gammaCorrection(gamma);
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 7)
//        {
//            Img.contrastStretching();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 8)
//        {
//            int L;
//            do {
//                cout << "\nEnter no. of Levels: ";
//                cin >> L;
//                if (L < 0)
//                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
//            } while (L < 0);
//
//            Img.posterization(L);
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 9)
//        {
//            Img.sharpness();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 10)
//        {
//            double theta;
//            do {
//                cout << "\nEnter Value of theta: ";
//                cin >> theta;
//                if (theta < 0)
//                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
//            } while (theta < 0);
//
//            bool crop;
//
//            cout << "Want to crop or not (1/0): ";
//            cin >> crop;
//
//            if (crop)
//            {
//                rotateClockwise(theta);
//                Res.saveImage("Result.pgm");
//            }
//            else
//            {
//                rotateClockwiseNoCrop(theta);
//                Res.saveImage("Result.pgm");
//            }
//
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 11)
//        {
//            double theta;
//            do {
//                cout << "\nEnter Value of theta: ";
//                cin >> theta;
//                if (theta < 0)
//                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
//            } while (theta < 0);
//
//            bool crop;
//
//            cout << "Want to crop or not (1/0): ";
//            cin >> crop;
//
//            if (crop)
//            {
//                rotateAntiClockwise(theta);
//                Res.saveImage("Result.pgm");            
//            }
//            else
//            {
//                rotateAntiClockwiseNoCrop(theta);
//                Res.saveImage("Result.pgm");
//            }
//            
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 12)
//        {
//            double n;
//            do {
//                cout << "\nEnter Ratio for resizing: ";
//                cin >> n;
//                if (n < 0)
//                    cout << "\nBE POSITIVE. PUSH NEGATIVITY AWAY!";
//                else if ((int)(n * Img.rows) > 10000)
//                    cout << "\nTOO BIG!";
//                else if ((int)(n * Img.cols) > 10000)
//                    cout << "\nTOO BIG";
//            } while (n < 0 || (int)(n * Img.rows) > 10000 || (int)(n * Img.cols) > 10000);
//
//            Img.resizing(n);
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 13)
//        {
//            int TR, TC, BR, BC;
//            cout << "\nCurrent Rows: " << Img.rows;
//            cout << "\nCurrent Columns: " << Img.cols;
//
//            do {
//                cout << "\nEnter col then row of Top left(starting from 0): ";
//                cin >> TC >> TR;
//                if (TC < 0 || TR < 0)
//                    cout << "\nNO COLUMN OR ROW CAN BE NEGATIVE BRO";
//                if (TC > Img.cols || TR > Img.rows)
//                    cout << "\nPLEASE DO NOT LIMIT THE CROSS";
//
//            } while ((TC < 0 || TC >= Img.cols) && (TR < 0 || TR >= Img.rows));
//
//            do{
//
//            cout << "\nEnter col then row of Right Bottom(starting from 0): ";
//            cin >> BC >> BR;
//            if (BC < 0 || BR < 0)
//                cout << "\nNO COLUMN OR ROW CAN BE NEGATIVE BRO";
//            if (BC > Img.cols || BR > Img.rows)
//                cout << "\nPLEASE DO NOT LIMIT THE CROSS";
//
//            } while ((BC < 0 || BC >= Img.cols) && (BR < 0 || BR >= Img.rows));
//
//            Img.cropping(TR, TC, BR, BC);
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 14)
//        {
//            do {
//                cout << "\nEnter other Image name to combine: ";
//                cin >> add;
//                check = Add.loadImage(add);
//                if (check == -1)
//                    cout << "\nCould not open Image\n";
//            } while (check == -1);
//
//            horizontalComb();
//
//            Res.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 15)
//        {
//            do {
//                cout << "\nEnter other Image name to combine: ";
//                cin >> add;
//                check = Add.loadImage(add);
//                if (check == -1)
//                    cout << "\nCould not open Image\n";
//            } while (check == -1);
//
//            verticalComb();
//
//            Res.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 16)
//        {
//            do {
//                cout << "\nEnter other Image name to combine: ";
//                cin >> add;
//                check = Add.loadImage(add);
//                if (check == -1)
//                    cout << "\nCould not open Image\n";
//            } while (check == -1);
//
//            weightedComb();
//
//            Res.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 17)
//        {
//            Img.mean();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 18)
//        {
//            Img.median();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 19)
//        {
//            int horz, vert;
//            cout << "Horizontal Movement: ";
//            cin >> horz;
//            cout << "Vertical Movement: ";
//            cin >> vert;
//
//            Img.translate(horz, vert);
//
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 20)
//        {
//            Img.emboss();
//            Img.saveImage("Result.pgm");
//            Img.loadImage("Result.pgm");
//        }
//        else if (choice == 0)
//        {
//            do{
//                cout << "\nEnter Name of img(with .pgm): ";
//                cin >> name;
//                check = Img.loadImage(name);
//                if (check == -1)
//                    cout << "\nCould not open Image\n";
//            } while (check == -1);
//        }
//        else if (choice == 99)
//        {
//            cout << "GOODBYE!!\n\n";
//        }
//    } while (choice != 99);
//    return 0;
//}