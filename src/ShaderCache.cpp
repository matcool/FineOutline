#include "ShaderCache.hpp"

using namespace std::string_view_literals;

static std::string shaderIconFrag = R"(
    #ifdef GL_ES
    precision mediump float;
    #endif

    varying vec4 v_fragmentColor;
    varying vec2 v_texCoord;
    uniform sampler2D CC_Texture0;

    void main() {
        vec4 c = texture2D(CC_Texture0, v_texCoord);

        float brightness = dot(c.rgb, vec3(1./3.)) / max(c.a, 0.001);
        float isOutline = smoothstep(0.5, 0.0, brightness);

        c.a = c.a * (1.0 - isOutline);
        gl_FragColor = c * v_fragmentColor;
    }
)";

static std::string shaderOutlineFrag = R"(
    #ifdef GL_ES
    precision mediump float;
    #endif

    varying vec4 v_fragmentColor;
    varying vec2 v_texCoord;
    uniform sampler2D CC_Texture0;

    void main() {
        vec4 c = texture2D(CC_Texture0, v_texCoord);

        float brightness = dot(c.rgb, vec3(1./3.)) / max(c.a, 0.001);
        float isOutline = smoothstep(0.75, 0.0, brightness);

        float offset = 0.003;
        vec2 offsets[4];
        offsets[0] = vec2(-offset, 0.0);
        offsets[1] = vec2(offset, 0.0);
        offsets[2] = vec2(0.0, -offset);
        offsets[3] = vec2(0.0, offset);

        for (int i = 0; i < 4; ++i) {
            vec4 n = texture2D(CC_Texture0, v_texCoord + offsets[i]);
            float b = dot(n.rgb, vec3(1./3.)) / max(n.a, 0.001);
            isOutline = max(isOutline, smoothstep(0.75, 0.0, b));
        }

        gl_FragColor = vec4(c.a * isOutline);
        gl_FragColor *= v_fragmentColor;
    }
)";

static const std::string shaderVertex = R"(
    attribute vec4 a_position;
    attribute vec2 a_texCoord;
    attribute vec4 a_color;

    #ifdef GL_ES
    varying lowp vec4 v_fragmentColor;
    varying mediump vec2 v_texCoord;
    #else
    varying vec4 v_fragmentColor;
    varying vec2 v_texCoord;
    #endif

    void main()	{
        gl_Position = CC_MVPMatrix * a_position;
        v_fragmentColor = a_color;
        v_texCoord = a_texCoord;
    }
)";

ShaderCache* ShaderCache::get() {
    static ShaderCache instance;
    return &instance;
}

CCGLProgram* ShaderCache::getProgram(std::string_view name) {
    auto* cache = CCShaderCache::sharedShaderCache();
    auto* shader = cache->programForKey(fmt::format("{}"_spr, name).c_str());
    if (shader == nullptr) {
        return this->createShader(name);
    } else {
        return shader;
    }
}

CCGLProgram* ShaderCache::createShader(std::string_view name) {
    std::string fragShader;
    if (name == "icon"sv) {
        fragShader = shaderIconFrag;
    } else if (name == "outline"sv) {
        fragShader = shaderOutlineFrag;
    }

    CCGLProgram* prg = new CCGLProgram();
    prg->initWithVertexShaderByteArray(shaderVertex.c_str(), fragShader.c_str());
    prg->addAttribute(kCCAttributeNamePosition, kCCVertexAttrib_Position);
    prg->addAttribute(kCCAttributeNameColor, kCCVertexAttrib_Color);
    prg->addAttribute(kCCAttributeNameTexCoord, kCCVertexAttrib_TexCoords);

    prg->autorelease();
    prg->link();
    prg->updateUniforms();

    CCShaderCache::sharedShaderCache()->addProgram(prg, fmt::format("{}"_spr, name).c_str());
    return prg;
}