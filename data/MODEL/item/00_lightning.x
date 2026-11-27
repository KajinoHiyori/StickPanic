xof 0302txt 0064
template Header {
 <3D82AB43-62DA-11cf-AB39-0020AF71E433>
 WORD major;
 WORD minor;
 DWORD flags;
}

template Vector {
 <3D82AB5E-62DA-11cf-AB39-0020AF71E433>
 FLOAT x;
 FLOAT y;
 FLOAT z;
}

template Coords2d {
 <F6F23F44-7686-11cf-8F52-0040333594A3>
 FLOAT u;
 FLOAT v;
}

template Matrix4x4 {
 <F6F23F45-7686-11cf-8F52-0040333594A3>
 array FLOAT matrix[16];
}

template ColorRGBA {
 <35FF44E0-6C7C-11cf-8F52-0040333594A3>
 FLOAT red;
 FLOAT green;
 FLOAT blue;
 FLOAT alpha;
}

template ColorRGB {
 <D3E16E81-7835-11cf-8F52-0040333594A3>
 FLOAT red;
 FLOAT green;
 FLOAT blue;
}

template IndexedColor {
 <1630B820-7842-11cf-8F52-0040333594A3>
 DWORD index;
 ColorRGBA indexColor;
}

template Boolean {
 <4885AE61-78E8-11cf-8F52-0040333594A3>
 WORD truefalse;
}

template Boolean2d {
 <4885AE63-78E8-11cf-8F52-0040333594A3>
 Boolean u;
 Boolean v;
}

template MaterialWrap {
 <4885AE60-78E8-11cf-8F52-0040333594A3>
 Boolean u;
 Boolean v;
}

template TextureFilename {
 <A42790E1-7810-11cf-8F52-0040333594A3>
 STRING filename;
}

template Material {
 <3D82AB4D-62DA-11cf-AB39-0020AF71E433>
 ColorRGBA faceColor;
 FLOAT power;
 ColorRGB specularColor;
 ColorRGB emissiveColor;
 [...]
}

template MeshFace {
 <3D82AB5F-62DA-11cf-AB39-0020AF71E433>
 DWORD nFaceVertexIndices;
 array DWORD faceVertexIndices[nFaceVertexIndices];
}

template MeshFaceWraps {
 <4885AE62-78E8-11cf-8F52-0040333594A3>
 DWORD nFaceWrapValues;
 Boolean2d faceWrapValues;
}

template MeshTextureCoords {
 <F6F23F40-7686-11cf-8F52-0040333594A3>
 DWORD nTextureCoords;
 array Coords2d textureCoords[nTextureCoords];
}

template MeshMaterialList {
 <F6F23F42-7686-11cf-8F52-0040333594A3>
 DWORD nMaterials;
 DWORD nFaceIndexes;
 array DWORD faceIndexes[nFaceIndexes];
 [Material]
}

template MeshNormals {
 <F6F23F43-7686-11cf-8F52-0040333594A3>
 DWORD nNormals;
 array Vector normals[nNormals];
 DWORD nFaceNormals;
 array MeshFace faceNormals[nFaceNormals];
}

template MeshVertexColors {
 <1630B821-7842-11cf-8F52-0040333594A3>
 DWORD nVertexColors;
 array IndexedColor vertexColors[nVertexColors];
}

template Mesh {
 <3D82AB44-62DA-11cf-AB39-0020AF71E433>
 DWORD nVertices;
 array Vector vertices[nVertices];
 DWORD nFaces;
 array MeshFace faces[nFaces];
 [...]
}

Header{
1;
0;
1;
}

Mesh {
 14;
 0.03644;29.69434;6.06092;,
 16.10424;19.27204;3.19240;,
 16.10424;19.27204;-3.19240;,
 0.03644;29.69434;-6.06091;,
 -15.97780;28.22583;-3.19240;,
 0.05644;14.16713;-4.84873;,
 0.05644;14.16713;4.84873;,
 -15.97780;28.22583;3.19240;,
 -11.35436;33.84025;-6.06092;,
 9.16908;10.85040;-4.84873;,
 -11.35436;33.84025;6.06092;,
 9.16908;10.85040;4.84873;,
 -0.07780;-0.37845;0.00000;,
 0.20424;47.87631;0.00000;;
 
 18;
 4;0,1,2,3;,
 4;4,5,6,7;,
 3;3,4,8;,
 3;5,2,9;,
 3;10,7,0;,
 3;11,1,6;,
 4;4,3,2,5;,
 4;0,7,6,1;,
 4;1,11,9,2;,
 3;11,12,9;,
 3;6,12,11;,
 3;9,12,5;,
 3;5,12,6;,
 3;8,10,13;,
 3;3,8,13;,
 3;0,3,13;,
 3;10,0,13;,
 4;8,4,7,10;;
 
 MeshMaterialList {
  1;
  18;
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0,
  0;;
  Material {
   0.462745;1.000000;0.894118;1.000000;;
   4.000000;
   0.560000;0.560000;0.560000;;
   0.000000;0.000000;0.000000;;
  }
 }
 MeshNormals {
  28;
  -0.659267;-0.751909;0.000000;,
  -0.009638;-0.026480;0.999603;,
  -0.009638;-0.026480;-0.999603;,
  0.880883;0.473335;0.000000;,
  -0.771944;0.635691;0.000000;,
  0.544189;0.838963;0.000000;,
  -0.030770;-0.084540;0.995945;,
  -0.030770;-0.084540;-0.995945;,
  -0.912737;-0.408547;0.000000;,
  0.771944;-0.635691;0.000000;,
  -0.013754;-0.044414;-0.998919;,
  -0.077673;-0.223015;-0.971716;,
  -0.027589;-0.082261;-0.996229;,
  0.016596;0.036037;-0.999213;,
  -0.077673;-0.223015;0.971716;,
  -0.013754;-0.044414;0.998919;,
  0.016596;0.036037;0.999213;,
  -0.027589;-0.082261;0.996229;,
  0.771944;-0.635691;0.000000;,
  0.771944;-0.635691;0.000000;,
  -0.114007;-0.313231;0.942809;,
  -0.114007;-0.313231;-0.942809;,
  -0.999957;0.009229;0.000000;,
  -0.771944;0.635691;0.000000;,
  0.114007;0.313231;-0.942809;,
  0.999957;-0.009229;-0.000000;,
  0.114007;0.313231;0.942809;,
  -0.771944;0.635690;0.000000;;
  18;
  4;3,5,5,3;,
  4;0,8,8,0;,
  3;10,11,2;,
  3;12,13,7;,
  3;1,14,15;,
  3;6,16,17;,
  4;11,10,13,12;,
  4;15,14,17,16;,
  4;18,19,19,18;,
  3;19,9,19;,
  3;17,20,6;,
  3;7,21,12;,
  3;8,22,8;,
  3;23,23,4;,
  3;10,2,24;,
  3;3,3,25;,
  3;1,15,26;,
  4;23,27,27,23;;
 }
 MeshTextureCoords {
  14;
  0.750000;0.714286;,
  0.000000;1.000000;,
  0.250000;1.000000;,
  0.500000;0.714286;,
  0.250000;1.000000;,
  0.500000;0.571429;,
  0.750000;0.571429;,
  0.000000;1.000000;,
  0.250000;0.714286;,
  0.250000;0.571429;,
  1.000000;0.714286;,
  1.000000;0.571429;,
  0.250000;0.000000;,
  0.500000;0.000000;;
 }
}
