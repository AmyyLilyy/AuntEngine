#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

const int mainColors = 8;
const int shades = 4;

uniform sampler2D texture0;
uniform ivec3 palette[mainColors * shades];

const int colorMargin = 256/(mainColors*shades);

// Color is indexed (0-(mainColors - 1))
// Shade is also indexed (0-(shades - 1))
ivec3 fetchPaletteColor(int color, int shade)
{
    return palette[shade*mainColors + color];
}

void main()
{
    vec3 color = texture(texture0, fragTexCoord).rgb;
    
    //We expect every color channel to match in value inside vec3 color from here
    int shade = int(mod(int(color.r * 255), 8));
    int mainColor = int((int(color.r * 255) - shade) / 8);
    vec3 final = fetchPaletteColor(mainColor, shade);

    finalColor = vec4(final / 255.0, 1.0);
}
