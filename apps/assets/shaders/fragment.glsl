#version 460 core
out vec4 FragColor;  
  
in VS_OUT {
  vec2 texCoords;
  flat uint texIndex;
} fs_in;

layout(binding = 1) uniform sampler2DArray tex;

void main()
{
    //FragColor = vec4((fs_in.texCoords + 1.0f) / 2, 1.0, 1.0);

  vec3 coords = vec3(fs_in.texCoords, fs_in.texIndex);
  FragColor = vec4(texture(tex, coords));
  //FragColor = vec4(fs_in.texCoords, 0.0f, 1.0f);
  //FragColor = vec4(fs_in.texIndex, 1.0f, 1.0f, 1.0f);
  //FragColor = vec4(coords, 1.0f);
  float gamma = 2.2;
  FragColor.rgb = pow(FragColor.rgb, vec3(1.0/gamma));
}
