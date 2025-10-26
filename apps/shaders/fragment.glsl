#version 460 core
out vec4 FragColor;  
  
in VS_OUT {
  vec2 texCoords;
} fs_in;

layout(binding = 1) uniform sampler2D tex;

void main()
{
    //FragColor = vec4((fs_in.texCoords + 1.0f) / 2, 1.0, 1.0);

  vec2 coords = fs_in.texCoords;
  if(gl_FrontFacing) coords.x = 1.0 - coords.x;
  FragColor = texture(tex, coords);
}
