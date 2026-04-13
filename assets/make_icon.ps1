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

public class IconMaker {
    public static Bitmap DrawIcon(int size) {
        var bmp = new Bitmap(size, size, PixelFormat.Format32bppArgb);
        var g = Graphics.FromImage(bmp);
        g.SmoothingMode = SmoothingMode.AntiAlias;
        g.TextRenderingHint = TextRenderingHint.AntiAliasGridFit;
        g.Clear(Color.Transparent);

        int pad = Math.Max(1, (int)(size * 0.04));
        int r = size - pad * 2;
        int radius = (int)(size * 0.22);

        var path = new GraphicsPath();
        path.AddArc(pad, pad, radius*2, radius*2, 180, 90);
        path.AddArc(pad + r - radius*2, pad, radius*2, radius*2, 270, 90);
        path.AddArc(pad + r - radius*2, pad + r - radius*2, radius*2, radius*2, 0, 90);
        path.AddArc(pad, pad + r - radius*2, radius*2, radius*2, 90, 90);
        path.CloseFigure();

        // Dark navy to cobalt gradient
        var bg = new LinearGradientBrush(
            new PointF(0, 0), new PointF(size, size),
            Color.FromArgb(255, 12, 35, 80),
            Color.FromArgb(255, 35, 85, 175));
        g.FillPath(bg, path);
        bg.Dispose();

        // Highlight shimmer on top half
        var hi = new LinearGradientBrush(
            new PointF(0, 0), new PointF(0, size * 0.5f),
            Color.FromArgb(50, 255, 255, 255),
            Color.FromArgb(0, 255, 255, 255));
        g.FillPath(hi, path);
        hi.Dispose();

        // Border
        var pen = new Pen(Color.FromArgb(100, 100, 160, 255), Math.Max(1f, size * 0.025f));
        g.DrawPath(pen, path);
        pen.Dispose();
        path.Dispose();

        if (size >= 48) {
            float lblSz = size * 0.12f;
            // "Unicode" top label
            var f1 = new Font("Segoe UI", lblSz, FontStyle.Regular, GraphicsUnit.Pixel);
            var br1 = new SolidBrush(Color.FromArgb(170, 160, 200, 255));
            var s1 = g.MeasureString("Unicode", f1);
            g.DrawString("Unicode", f1, br1, (size - s1.Width) / 2f, size * 0.07f);
            f1.Dispose(); br1.Dispose();

            // Big Bengali "বি" gold
            float bigSz = size * 0.30f;
            var f2 = new Font("Nirmala UI", bigSz, FontStyle.Bold, GraphicsUnit.Pixel);
            var br2 = new SolidBrush(Color.FromArgb(255, 255, 215, 55));
            string bi = "\u09AC\u09BF";
            var s2 = g.MeasureString(bi, f2);
            g.DrawString(bi, f2, br2, (size - s2.Width) / 2f, size * 0.19f);
            f2.Dispose(); br2.Dispose();

            // Arrow ⇄ light blue
            float arrSz = size * 0.17f;
            var f3 = new Font("Segoe UI Symbol", arrSz, FontStyle.Regular, GraphicsUnit.Pixel);
            var br3 = new SolidBrush(Color.FromArgb(255, 120, 195, 255));
            string arr = "\u21C4";
            var s3 = g.MeasureString(arr, f3);
            g.DrawString(arr, f3, br3, (size - s3.Width) / 2f, size * 0.52f);
            f3.Dispose(); br3.Dispose();

            // "Bijoy" bottom label
            var f4 = new Font("Segoe UI", lblSz, FontStyle.Regular, GraphicsUnit.Pixel);
            var br4 = new SolidBrush(Color.FromArgb(170, 160, 200, 255));
            var s4 = g.MeasureString("Bijoy", f4);
            g.DrawString("Bijoy", f4, br4, (size - s4.Width) / 2f, size * 0.77f);
            f4.Dispose(); br4.Dispose();
        } else if (size >= 24) {
            float f2 = size * 0.52f;
            var f = new Font("Nirmala UI", f2, FontStyle.Bold, GraphicsUnit.Pixel);
            var br = new SolidBrush(Color.FromArgb(255, 255, 215, 55));
            string bi = "\u09AC\u09BF";
            var s = g.MeasureString(bi, f);
            g.DrawString(bi, f, br, (size - s.Width) / 2f, (size - s.Height) / 2f);
            f.Dispose(); br.Dispose();
        } else {
            var f = new Font("Segoe UI", size * 0.60f, FontStyle.Bold, GraphicsUnit.Pixel);
            var br = new SolidBrush(Color.FromArgb(255, 255, 215, 55));
            g.DrawString("B", f, br, size * 0.12f, size * 0.08f);
            f.Dispose(); br.Dispose();
        }

        g.Dispose();
        return bmp;
    }

    public static void WriteIco(string outputPath, int[] sizes) {
        var bitmaps = new Bitmap[sizes.Length];
        var streams = new MemoryStream[sizes.Length];
        for (int i = 0; i < sizes.Length; i++) {
            bitmaps[i] = DrawIcon(sizes[i]);
            streams[i] = new MemoryStream();
            bitmaps[i].Save(streams[i], ImageFormat.Png);
        }
        using (var bw = new BinaryWriter(File.Create(outputPath))) {
            bw.Write((ushort)0);
            bw.Write((ushort)1);
            bw.Write((ushort)sizes.Length);
            int dataOffset = 6 + sizes.Length * 16;
            for (int i = 0; i < sizes.Length; i++) {
                byte w = (byte)(sizes[i] == 256 ? 0 : sizes[i]);
                byte h = (byte)(sizes[i] == 256 ? 0 : sizes[i]);
                bw.Write(w); bw.Write(h);
                bw.Write((byte)0); bw.Write((byte)0);
                bw.Write((ushort)1); bw.Write((ushort)32);
                bw.Write((uint)streams[i].Length);
                bw.Write((uint)dataOffset);
                dataOffset += (int)streams[i].Length;
            }
            foreach (var ms in streams)
                bw.Write(ms.ToArray());
        }
        for (int i = 0; i < sizes.Length; i++) {
            bitmaps[i].Dispose();
            streams[i].Dispose();
        }
    }
}
"@

$out = "H:\Projects\Unicode to bijoy\assets\app.ico"
[IconMaker]::WriteIco($out, @(256, 64, 48, 32, 16))
Write-Host "Icon created: $out"
