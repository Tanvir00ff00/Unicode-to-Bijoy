Add-Type -AssemblyName System.Drawing

Add-Type -ReferencedAssemblies @(
    [System.Reflection.Assembly]::LoadWithPartialName('System.Drawing').Location
) -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Text;
using System.Drawing.Imaging;
using System.IO;

public class BmpMaker {

    // 164x314 pixels - NSIS welcome/finish page sidebar banner
    public static void MakeBanner(string path) {
        int W = 164, H = 314;
        var bmp = new Bitmap(W, H, PixelFormat.Format24bppRgb);
        var g = Graphics.FromImage(bmp);
        g.SmoothingMode = SmoothingMode.AntiAlias;
        g.TextRenderingHint = TextRenderingHint.AntiAliasGridFit;

        // Deep navy to cobalt vertical gradient
        var bg = new LinearGradientBrush(
            new PointF(0, 0), new PointF(0, H),
            Color.FromArgb(12, 35, 80),
            Color.FromArgb(25, 65, 140));
        g.FillRectangle(bg, 0, 0, W, H);
        bg.Dispose();

        // Subtle dot grid pattern
        using (var dotBr = new SolidBrush(Color.FromArgb(20, 255, 255, 255))) {
            for (int y = 8; y < H; y += 16)
                for (int x = 8; x < W; x += 16)
                    g.FillEllipse(dotBr, x-1, y-1, 2, 2);
        }

        // Glowing circle decoration top-center
        int cx = W / 2, cy = 80, cr = 55;
        using (var glow = new PathGradientBrush(MakeCirclePath(cx, cy, cr + 20))) {
            glow.CenterColor = Color.FromArgb(60, 80, 150, 255);
            glow.SurroundColors = new Color[] { Color.FromArgb(0, 0, 0, 0) };
            g.FillPath(glow, MakeCirclePath(cx, cy, cr + 20));
        }
        // Draw circle outline
        using (var p = new Pen(Color.FromArgb(120, 100, 160, 255), 2f))
            g.DrawEllipse(p, cx-cr, cy-cr, cr*2, cr*2);

        // Bengali "বি" inside circle
        using (var f = new Font("Nirmala UI", 30f, FontStyle.Bold, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(255, 255, 215, 55))) {
            string bi = "\u09AC\u09BF";
            var s = g.MeasureString(bi, f);
            g.DrawString(bi, f, br, cx - s.Width/2f, cy - s.Height/2f);
        }

        // Arrow ⇄
        using (var f = new Font("Segoe UI Symbol", 20f, FontStyle.Regular, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(255, 120, 195, 255))) {
            string arr = "\u21C4";
            var s = g.MeasureString(arr, f);
            g.DrawString(arr, f, br, cx - s.Width/2f, cy + cr + 10f);
        }

        // App name vertical text block
        using (var f = new Font("Segoe UI", 13f, FontStyle.Bold, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(255, 220, 235, 255))) {
            g.DrawString("Unicode", f, br, 20f, 175f);
        }
        using (var f = new Font("Segoe UI", 11f, FontStyle.Regular, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(180, 160, 200, 255))) {
            g.DrawString("to", f, br, 40f, 194f);
        }
        using (var f = new Font("Segoe UI", 13f, FontStyle.Bold, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(255, 220, 235, 255))) {
            g.DrawString("Bijoy", f, br, 20f, 212f);
        }

        // Thin horizontal separator line
        using (var p = new Pen(Color.FromArgb(60, 255, 255, 255), 1f))
            g.DrawLine(p, 15, 240, W-15, 240);

        // Version label
        using (var f = new Font("Segoe UI", 9f, FontStyle.Regular, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(120, 160, 200, 255))) {
            g.DrawString("v1.0.0", f, br, 20f, 248f);
        }

        g.Dispose();
        bmp.Save(path, ImageFormat.Bmp);
        bmp.Dispose();
    }

    // 150x57 pixels - NSIS header right-side image
    public static void MakeHeader(string path) {
        int W = 150, H = 57;
        var bmp = new Bitmap(W, H, PixelFormat.Format24bppRgb);
        var g = Graphics.FromImage(bmp);
        g.SmoothingMode = SmoothingMode.AntiAlias;
        g.TextRenderingHint = TextRenderingHint.AntiAliasGridFit;

        // White to light-blue gradient (matches MUI2 default header)
        var bg = new LinearGradientBrush(
            new PointF(0, 0), new PointF(W, H),
            Color.White,
            Color.FromArgb(220, 230, 248));
        g.FillRectangle(bg, 0, 0, W, H);
        bg.Dispose();

        // Small icon circle
        int cx = W - 35, cy = H / 2, cr = 20;
        using (var circleBr = new LinearGradientBrush(
            new PointF(cx - cr, cy - cr), new PointF(cx + cr, cy + cr),
            Color.FromArgb(30, 60, 120),
            Color.FromArgb(50, 100, 200))) {
            g.FillEllipse(circleBr, cx-cr, cy-cr, cr*2, cr*2);
        }
        using (var p = new Pen(Color.FromArgb(80, 60, 100, 180), 1.5f))
            g.DrawEllipse(p, cx-cr, cy-cr, cr*2, cr*2);

        // "বি" inside mini circle
        using (var f = new Font("Nirmala UI", 15f, FontStyle.Bold, GraphicsUnit.Pixel))
        using (var br = new SolidBrush(Color.FromArgb(255, 255, 215, 55))) {
            string bi = "\u09AC\u09BF";
            var s = g.MeasureString(bi, f);
            g.DrawString(bi, f, br, cx - s.Width/2f, cy - s.Height/2f);
        }

        g.Dispose();
        bmp.Save(path, ImageFormat.Bmp);
        bmp.Dispose();
    }

    static GraphicsPath MakeCirclePath(int cx, int cy, int r) {
        var p = new GraphicsPath();
        p.AddEllipse(cx-r, cy-r, r*2, r*2);
        return p;
    }
}
"@

[BmpMaker]::MakeBanner("H:\Projects\Unicode to bijoy\assets\installer_banner.bmp")
[BmpMaker]::MakeHeader("H:\Projects\Unicode to bijoy\assets\installer_header.bmp")
Write-Host "Bitmaps created."
