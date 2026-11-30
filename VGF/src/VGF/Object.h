#pragma once

#include "Renderer.h"
#include "Material.h"

#include "Model.h"

namespace VGF
{
    class Object
    {
    public:
        Object(Model& model) : model(model) {}
        Object(std::string_view modelPath) : _ownedModel(std::make_unique<Model>(modelPath)), model(*_ownedModel) {}
        ~Object() = default;

        bool relativeToCamera = false;

        virtual void Render(const Camera& camera);
        void Render(const Camera& camera, const Shader& config);

        //void SetModel(Model& model) { model = model; }
        //void SetConfig(const Shader& config) { _model->config = config; }

        virtual void SetPosition(const float& x, const float& y, const float& z) { _position = glm::vec3(x, y, z); }
        void SetPosition(const glm::vec3& position) { SetPosition(position.x, position.y, position.z); }

        virtual void SetRotation(const glm::quat& rotation) { _rotation = rotation; }
        void SetRotation(const float& x, const float& y, const float& z) { SetRotation(glm::quat(glm::radians(glm::vec3(x, y, z))));}
        void SetRotation(const glm::vec3& rotation) { SetRotation(rotation.x, rotation.y, rotation.z); }

        glm::quat GetRotation() const { return _rotation; }
        glm::vec3 GetPosition() const {  return _position; }

        virtual void SetScale(const float& x, const float& y, const float& z) { _scale = glm::vec3(x, y, z); }
        void SetScale(const glm::vec3& scale) { SetScale(scale.x, scale.y, scale.z); }

        void LookAt(const glm::vec3 lookingPosition, const float xOffset = 0.f, const float yOffset = 0.f);
        virtual glm::mat4 CreateModelMatrix(const glm::mat4& matrix);

        glm::mat4 parentMatrix = glm::mat4(1.f);

    protected:
        std::unique_ptr<Model> _ownedModel;
        glm::vec3 _position = glm::vec3(0.f, 0.f, 0.f);
        glm::quat _rotation = glm::quat(0.f, 0.f, 1.f, 0.f);
        glm::vec3 _scale = glm::vec3(1.f, 1.f, 1.f);
    private:

    public:
        Model& model;
    };
    
} 
