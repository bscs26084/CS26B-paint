// Roll number: 26084

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
Picture backup;
Picture temp;


void put_pixel(Picture& p, int x, int y, int r, int g, int b)
{
    if (x >= 0 && x < p.W && y >= 0 && y < p.H)
    {
        p.pic[y][x][0] = r;
        p.pic[y][x][1] = g;
        p.pic[y][x][2] = b;
    }
}


void fill_canvas(Picture& p, int r, int g, int b)
{
    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {
            put_pixel(p, x, y, r, g, b);
            x++;
        }
        y++;
    }
}

bool load_bmp(Picture& p, const char filename[])
{
    ifstream file(filename, ios::binary);
    if (!file)
    {
        cout << "Error: Could not open " << filename << "\n";
        return false;
    }


    unsigned char header[54];
    file.read((char*)header, 54);

    if (header[0] != 'B' || header[1] != 'M')
    {
        cout << "Error: Not a valid BMP file\n";
        return false;
    }

    int data_offset = header[10] + header[11] * 256 + header[12] * 65536 + header[13] * 16777216;
    int width = header[18] + header[19] * 256 + header[20] * 65536 + header[21] * 16777216;
    int height = header[22] + header[23] * 256 + header[24] * 65536 + header[25] * 16777216;
    int bpp = header[28] + header[29] * 256;

    if (data_offset != 54)
    {
        cout << "Error: Unsupported BMP header size\n";
        return false;
    }
    if (bpp != 24)
    {
        cout << "Error: Only 24 bit BMP files are supported\n";
        return false;
    }
    if (width <= 0 || width > 1000 || height <= 0 || height > 1000)
    {
        cout << "Error: Max image size is 1000 x 1000\n";
        return false;
    }

    int row_bytes = width * 3;
    int padding = (4 - (row_bytes % 4)) % 4;
    char dummy[3];
    int y = height - 1;
    while (y >= 0)
    {
        int x = 0;
        while (x < width)
        {
            unsigned char bgr[3];
            file.read((char*)bgr, 3);

            p.pic[y][x][0] = bgr[2]; // red
            p.pic[y][x][1] = bgr[1]; // gren
            p.pic[y][x][2] = bgr[0]; // blue
            x++;
        }
        file.read(dummy, padding);
        y--;
    }

    p.W = width;
    p.H = height;
    cout << "Loaded " << filename << " (" << p.W << " x " << p.H << ")\n";
    return true;
}

    void Save(Picture& p)
    {
        char filename[100];
        cout << "Enter name for te file to be saved with = ";
        cin >> filename;

        ofstream file(filename, ios::binary);
        if (!file) {
            cout << "Error: Could not create " << filename << "\n";
            return;
        }

        int row_bytes = p.W * 3;
        int padding = (4 - (row_bytes % 4)) % 4;
        int pixel_data_size = (row_bytes + padding) * p.H;
        int file_size = 54 + pixel_data_size;

        unsigned char header[54] = { 0 };

        header[0] = 'B';
        header[1] = 'M';

        header[2] = file_size % 256;
        header[3] = (file_size / 256) % 256;
        header[4] = (file_size / 65536) % 256;
        header[5] = (file_size / 16777216) % 256;

        header[10] = 54;

        header[14] = 40;

        header[18] = p.W % 256;
        header[19] = (p.W / 256) % 256;
        header[20] = (p.W / 65536) % 256;
        header[21] = (p.W / 16777216) % 256;

        header[22] = p.H % 256;
        header[23] = (p.H / 256) % 256;
        header[24] = (p.H / 65536) % 256;
        header[25] = (p.H / 16777216) % 256;

        header[26] = 1;

        header[28] = 24;

        header[34] = pixel_data_size % 256;
        header[35] = (pixel_data_size / 256) % 256;
        header[36] = (pixel_data_size / 65536) % 256;
        header[37] = (pixel_data_size / 16777216) % 256;

        file.write((char*)header, 54);

        unsigned char pad[3] = { 0, 0, 0 };
        int y = p.H - 1;
        while (y >= 0) {
            int x = 0;
            while (x < p.W) {
                unsigned char bgr[3];
                bgr[0] = p.pic[y][x][2]; // blue
                bgr[1] = p.pic[y][x][1]; // green
                bgr[2] = p.pic[y][x][0]; // red
                file.write((char*)bgr, 3);
                x++;
            }
            file.write((char*)pad, padding);
            y--;
        }

        file.close();
        cout << "file saved successfully\n";
    }


void grey(Picture& p)
{
    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {
            int r = p.pic[y][x][0];
            int g = p.pic[y][x][1];
            int b = p.pic[y][x][2];

            int average = (r + g + b) / 3;

            p.pic[y][x][0] = average;
            p.pic[y][x][1] = average;
            p.pic[y][x][2] = average;
            x++;
        }
        y++;
    }

}

void red(Picture& p)
{
    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {

            p.pic[y][x][1] = 0;
            p.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }

}


void blue(Picture& p)
{
    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {

            p.pic[y][x][0] = 0;
            p.pic[y][x][1] = 0;
            x++;
        }
        y++;
    }

}

void tint(Picture& p, int tintred, int tintgreen, int tintblue)
{
    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {
            p.pic[y][x][0] = (p.pic[y][x][0] + tintred) / 2;
            p.pic[y][x][1] = (p.pic[y][x][1] + tintgreen) / 2;
            p.pic[y][x][2] = (p.pic[y][x][2] + tintblue) / 2;
            x++;
        }
        y++;
    }
}


void mirror(Picture& p, int mode)
{
    temp.W = p.W;
    temp.H = p.H;

    if (mode == 1)
    {
        int y = 0;
        while (y < p.H)
        {
            int x = 0;
            while (x < p.W)
            {
                int new_x = p.W - 1 - x;

                temp.pic[y][new_x][0] = p.pic[y][x][0];
                temp.pic[y][new_x][1] = p.pic[y][x][1];
                temp.pic[y][new_x][2] = p.pic[y][x][2];
                x++;
            }
            y++;
        }
        p = temp;
    }


    else if (mode == 2)
    {
        int y = 0;
        while (y < p.H)
        {
            int new_y = p.H - 1 - y;

            int x = 0;
            while (x < p.W)
            {
                temp.pic[new_y][x][0] = p.pic[y][x][0];
                temp.pic[new_y][x][1] = p.pic[y][x][1];
                temp.pic[new_y][x][2] = p.pic[y][x][2];
                x++;
            }
            y++;
        }
        p = temp;

    }
}

void border(Picture& p, int t, int r, int g, int b)
{
    if (t <= 0) return;

    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {
            if (x < t || x >= p.W - t || y < t || y >= p.H - t)
            {
                put_pixel(p, x, y, r, g, b);
            }
            x++;
        }
        y++;
    }
}

void frame(Picture& p, int t, int r, int g, int b)
{
    if (t <= 0) return;

    int new_W = p.W + 2 * t;
    int new_H = p.H + 2 * t;

    if (new_W > 1000 || new_H > 1000)
    {
        cout << "Error: Framed image (" << new_W << " x " << new_H
            << ") exceeds 1000 x 1000 max size!\n";
        return;
    }

    temp.W = new_W;
    temp.H = new_H;
    fill_canvas(temp, r, g, b);

    // Copy original image into the center, shifted by (t, t)
    int y = 0;
    while (y < p.H)
    {
        int x = 0;
        while (x < p.W)
        {
            temp.pic[y + t][x + t][0] = p.pic[y][x][0];
            temp.pic[y + t][x + t][1] = p.pic[y][x][1];
            temp.pic[y + t][x + t][2] = p.pic[y][x][2];
            x++;
        }
        y++;
    }

    p = temp;
    cout << "Framed image new size: " << p.W << " x " << p.H << "\n";
}

void crop(Picture& p, int x1, int y1, int x2, int y2)
{
    // Swap if the user entered the corners in reverse order
    if (x1 > x2)
    {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2)
    {
        int t = y1;
        y1 = y2;
        y2 = t;
    }

    int new_W = x2 - x1 + 1;
    int new_H = y2 - y1 + 1;

    temp.W = new_W;
    temp.H = new_H;

    int y = 0;
    while (y < new_H)
    {
        int x = 0;
        while (x < new_W)
        {
            temp.pic[y][x][0] = p.pic[y1 + y][x1 + x][0]; // red
            temp.pic[y][x][1] = p.pic[y1 + y][x1 + x][1]; // green
            temp.pic[y][x][2] = p.pic[y1 + y][x1 + x][2]; // blue
            x++;
        }
        y++;
    }

    p = temp;
    cout << "Cropped image new size: " << p.W << " x " << p.H << "\n";
}

void stretch(Picture& p, double sx, double sy)
{
    int newW = p.W * sx;
    int newH = p.H * sy;

    if (newW <= 0 || newH <= 0 || newW > 1000 || newH > 1000)
    {
        cout << "Invalid size\n";
        return;
    }

    temp.W = newW;
    temp.H = newH;

    int y = 0;
    while (y < newH)
    {
        int x = 0;
        while (x < newW)
        {
            int oldX = x / sx;
            int oldY = y / sy;

            if (oldX >= p.W) oldX = p.W - 1;
            if (oldY >= p.H) oldY = p.H - 1;

            temp.pic[y][x][0] = p.pic[oldY][oldX][0];
            temp.pic[y][x][1] = p.pic[oldY][oldX][1];
            temp.pic[y][x][2] = p.pic[oldY][oldX][2];

            x++;
        }
        y++;
    }

    p = temp;
}

void scale(Picture& p, double s)
{
    stretch(p, s, s);
}

void line(Picture& p, int x1, int y1, int x2, int y2, int r, int g, int b)
{
    int x_diff = x2 - x1;
    int y_diff = y2 - y1;

    int x_dist = x_diff;
    int y_dist = y_diff;
    if (x_dist < 0)
    {
        x_dist = -x_dist;
    }
    if (y_dist < 0)
    {
        y_dist = -y_dist;
    }

    int steps = x_dist;
    if (y_dist > x_dist)
    {
        steps = y_dist;
    }

    if (steps == 0)
    {
        put_pixel(p, x1, y1, r, g, b);
        return;
    }

    double x_step = (double)x_diff / steps;
    double y_step = (double)y_diff / steps;

    double current_x = x1;
    double current_y = y1;

    int i = 0;
    while (i <= steps)
    {
        put_pixel(p, current_x, current_y, r, g, b);
        current_x = current_x + x_step;
        current_y = current_y + y_step;
        i++;
    }
}

void rectangle(Picture& p, int x1, int y1, int x2, int y2, int r, int g, int b)
{
    line(p, x1, y1, x2, y1, r, g, b);
    line(p, x1, y2, x2, y2, r, g, b);
    line(p, x1, y1, x1, y2, r, g, b);
    line(p, x2, y1, x2, y2, r, g, b);
}

void triangle(Picture& p, int x1, int y1, int x2, int y2, int x3, int y3, int r, int g, int b)
{
    line(p, x1, y1, x2, y2, r, g, b);
    line(p, x2, y2, x3, y3, r, g, b);
    line(p, x3, y3, x1, y1, r, g, b);
}

void arc(Picture& p, int center_x, int center_y, int radius, double start_angle, double end_angle, int r, int g, int b)
{
    double angle = start_angle;
    while (angle <= end_angle)
    {
        double radians = angle * 3.14159 / 180.0;
        int x = center_x + radius * cos(radians);
        int y = center_y + radius * sin(radians);

        put_pixel(p, x, y, r, g, b);
        angle = angle + 0.1;
    }
}

void circle(Picture& p, int center_x, int center_y, int radius, int r, int g, int b)
{
    arc(p, center_x, center_y, radius, 0, 360, r, g, b);
}


void text(Picture& p, char msg[], int x, int y, int size, int r, int g, int b)
{
    int w = size;
    int h = size * 2;
    int i = 0;

    while (msg[i] != '\0')
    {
        char c = msg[i];
        int mx = x + w / 2;
        int my = y + h / 2;

        if (c == 'A' || c == 'a')
        {
            line(p, x, y + h, x, y, r, g, b);
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
        }
        else if (c == 'B' || c == 'b')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, mx, y, r, g, b);
            line(p, mx, y, mx, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x + w, my, x + w, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == 'C' || c == 'c')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == 'D' || c == 'd')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, mx, y, r, g, b);
            line(p, mx, y, x + w, my, r, g, b);
            line(p, x + w, my, mx, y + h, r, g, b);
            line(p, mx, y + h, x, y + h, r, g, b);
        }
        else if (c == 'E' || c == 'e')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == 'F' || c == 'f')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
        }
        else if (c == 'G' || c == 'g')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
            line(p, x + w, y + h, x + w, my, r, g, b);
            line(p, mx, my, x + w, my, r, g, b);
        }
        else if (c == 'H' || c == 'h')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
        }
        else if (c == 'I' || c == 'i')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, mx, y, mx, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == 'J' || c == 'j')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, mx, y, mx, y + h, r, g, b);
            line(p, x, y + h, mx, y + h, r, g, b);
        }
        else if (c == 'K' || c == 'k')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, my, x + w, y, r, g, b);
            line(p, x, my, x + w, y + h, r, g, b);
        }
        else if (c == 'L' || c == 'l')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == 'M' || c == 'm')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, mx, my, r, g, b);
            line(p, mx, my, x + w, y, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
        }
        else if (c == 'N' || c == 'n')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, x + w, y + h, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
        }
        else if (c == 'O' || c == 'o')
        {
            rectangle(p, x, y, x + w, y + h, r, g, b);
        }
        else if (c == 'P' || c == 'p')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x + w, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
        }
        else if (c == 'Q' || c == 'q')
        {
            rectangle(p, x, y, x + w, y + h, r, g, b);
            line(p, mx, my, x + w, y + h, r, g, b);
        }
        else if (c == 'R' || c == 'r')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x + w, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x, my, x + w, y + h, r, g, b);
        }
        else if (c == 'S' || c == 's')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, y, x, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x + w, my, x + w, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == 'T' || c == 't')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, mx, y, mx, y + h, r, g, b);
        }
        else if (c == 'U' || c == 'u')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
        }
        else if (c == 'V' || c == 'v')
        {
            line(p, x, y, mx, y + h, r, g, b);
            line(p, mx, y + h, x + w, y, r, g, b);
        }
        else if (c == 'W' || c == 'w')
        {
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, y + h, mx, my, r, g, b);
            line(p, mx, my, x + w, y + h, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
        }
        else if (c == 'X' || c == 'x')
        {
            line(p, x, y, x + w, y + h, r, g, b);
            line(p, x + w, y, x, y + h, r, g, b);
        }
        else if (c == 'Y' || c == 'y')
        {
            line(p, x, y, mx, my, r, g, b);
            line(p, x + w, y, mx, my, r, g, b);
            line(p, mx, my, mx, y + h, r, g, b);
        }
        else if (c == 'Z' || c == 'z')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == '0')
        {
            rectangle(p, x, y, x + w, y + h, r, g, b);
            line(p, x, y + h, x + w, y, r, g, b);
        }
        else if (c == '1')
        {
            line(p, mx, y, mx, y + h, r, g, b);
        }
        else if (c == '2')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x + w, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x, my, x, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == '3')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == '4')
        {
            line(p, x, y, x, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
        }
        else if (c == '5')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, y, x, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x + w, my, x + w, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == '6')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, y, x, y + h, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x + w, my, x + w, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }
        else if (c == '7')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
        }
        else if (c == '8')
        {
            rectangle(p, x, y, x + w, y + h, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
        }
        else if (c == '9')
        {
            line(p, x, y, x + w, y, r, g, b);
            line(p, x, y, x, my, r, g, b);
            line(p, x, my, x + w, my, r, g, b);
            line(p, x + w, y, x + w, y + h, r, g, b);
            line(p, x, y + h, x + w, y + h, r, g, b);
        }

        x = x + w + 10;
        i++;
    }
}

int read_number()
{
    int num;
    cout << "Enter a number = ";
    cin >> num;
    return num;
}

int main()
{
    int choice;
    cout << "1. Blank canvas (900 x 600)\n";
    cout << "2. Load a BMP image\n";
    cout << "Enter your choice = ";
    cin >> choice;

    if (choice == 1) {
        img.W = 900;
        img.H = 600;
        fill_canvas(img, 255, 255, 255);
    }
    else if (choice == 2) {
        char filename[100];
        cout << "Enter BMP filename = ";
        cin >> filename;

        if (!load_bmp(img, filename)) {
            return 1;
        }
    }
    else {
        cout << "Invalid choice.\n";
        return 1;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit | S : save\n";
    cout << "1: Black | 2: Red | 3: Green | 4: White\n";
    cout << "Color Filters -> G: Grey | R: Red | B: Blue | T: Tint\n";
    cout << "Press U to reset Canvas or Bmp\n";
    cout << "Press M to Mirror Image, O for Bordering Image And Press F for Frame \n";
    cout << "Press C to Crop Image, Z to Scale Image, And X to Stretch Image \n";
    cout << "Press L for Line, E for Rectangle, V for Triangle\n";
    cout << "Press I for Circle, A for Arc\n";
    cout << "Press W for Text, N to Read Number\n";

    int brush_r = 0;
    int brush_g = 0;
    int brush_b = 0;

    backup = img;
    while (display(img, 60))
    {
        if (is_key_pressed('1')) {
            brush_r = 0;   brush_g = 0;   brush_b = 0;    // Black
        }
        if (is_key_pressed('2')) {
            brush_r = 255; brush_g = 0;   brush_b = 0;    // Red
        }
        if (is_key_pressed('3')) {
            brush_r = 0;   brush_g = 255; brush_b = 0;    // Green
        }
        if (is_key_pressed('4')) {
            brush_r = 255; brush_g = 255; brush_b = 255;  // White
        }
        if (is_key_pressed('S'))
        {
            Save(img);
        }
        if (is_key_pressed('L'))
        {
            int x1, y1, x2, y2, r, g, b;
            cout << "Enter x1 y1 x2 y2 r g b = ";
            cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b;
            line(img, x1, y1, x2, y2, r, g, b);
        }
        if (is_key_pressed('E'))
        {
            int x1, y1, x2, y2, r, g, b;
            cout << "Enter x1 y1 x2 y2 r g b = ";
            cin >> x1 >> y1 >> x2 >> y2 >> r >> g >> b;
            rectangle(img, x1, y1, x2, y2, r, g, b);
        }
        if (is_key_pressed('V'))
        {
            int x1, y1, x2, y2, x3, y3, r, g, b;
            cout << "Enter x1 y1 x2 y2 x3 y3 r g b = ";
            cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3 >> r >> g >> b;
            triangle(img, x1, y1, x2, y2, x3, y3, r, g, b);
        }
        if (is_key_pressed('I'))
        {
            int center_x, center_y, radius, r, g, b;
            cout << "Enter center_x center_y radius r g b = ";
            cin >> center_x >> center_y >> radius >> r >> g >> b;
            circle(img, center_x, center_y, radius, r, g, b);
        }
        if (is_key_pressed('W'))
        {
            char msg[100];
            int x, y, size, r, g, b;
            cout << "Enter text = ";
            cin.ignore();
            cin.getline(msg, 100);
            cout << "Enter x y size r g b = ";
            cin >> x >> y >> size >> r >> g >> b;
            text(img, msg, x, y, size, r, g, b);
        }
        if (is_key_pressed('N'))
        {
            int num = read_number();
            cout << "Number entered = " << num << "\n";
        }
        if (is_key_pressed('A'))
        {
            int center_x, center_y, radius, r, g, b;
            double start_angle, end_angle;
            cout << "Enter center_x center_y radius start_angle end_angle r g b = ";
            cin >> center_x >> center_y >> radius >> start_angle >> end_angle >> r >> g >> b;
            arc(img, center_x, center_y, radius, start_angle, end_angle, r, g, b);
        }
        
        if (is_key_pressed('Z'))
        {
            double factor;
            cout << "Enter scale factor (e.g. 0.5 for half, 1.5 for larger): ";
            cin >> factor;
            scale(img, factor);
        }
        if (is_key_pressed('X'))
        {
            double sx, sy;
            cout << "Enter stretch factors (sx sy, e.g. 0.5 1.0): ";
            cin >> sx >> sy;
            stretch(img, sx, sy);
        }
        if (is_key_pressed('C'))
        {
            int x1, y1, x2, y2;
            cout << "Enter crop corners (x1 y1 x2 y2) make sure the crop is withing the pic size: ";
            cin >> x1 >> y1 >> x2 >> y2;
            crop(img, x1, y1, x2, y2);
        }
        if (is_key_pressed('G'))
        {
            grey(img);
        }
        if (is_key_pressed('R'))
        {
            red(img);
        }

        if (is_key_pressed('B'))
        {
            blue(img);
        }
        if (is_key_pressed('U'))
        {
            img = backup;
        }
        if (is_key_pressed('T'))
        {
            int tintred, tintgreen, tintblue;
            cout << "Enter tint color (R G B from 0-255, e.g. 0 100 255): ";
            cin >> tintred >> tintgreen >> tintblue;
            tint(img, tintred, tintgreen, tintblue);
        }

        if (is_key_pressed('F'))
        {
            int t, r, g, b;
            cout << "Enter frame thickness and color (thickness red green blue, e.g. 30 255 215 0): ";
            cin >> t >> r >> g >> b;
            frame(img, t, r, g, b);
        }
        if (is_key_pressed('M'))
        {
            int mode;
            cout << "Mirror (1: Horizontal, 2: Vertical): ";
            cin >> mode;
            mirror(img, mode);
        }
        if (is_key_pressed('O'))
        {
            int t, r, g, b;
            cout << "Enter border thickness and color (thickness red green blue, e.g. 20 255 0 0): ";
            cin >> t >> r >> g >> b;
            border(img, t, r, g, b);
        }
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q'))
        {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed())
        {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down())
        {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2)
                {
                    int px = pos.x + dx;
                    int py = pos.y + dy;

                    put_pixel(img, pos.x + dx, pos.y + dy, brush_r, brush_g, brush_b);

                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app     
*/