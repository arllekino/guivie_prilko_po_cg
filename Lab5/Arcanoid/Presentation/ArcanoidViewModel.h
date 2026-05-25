#pragma once
#include "../Model/ArcanoidModel.h"

class ArcanoidViewModel : private IObserver<ArcanoidModel::StatePtr>
{
public:
    explicit ArcanoidViewModel(std::shared_ptr<ArcanoidModel> model) : m_model(std::move(model))
    {
        BindToModel();
    }

    [[nodiscard]] ArcanoidModel::StatePtr GetState() const
    {
        return m_state;
    }

    void Update(const double deltaTime)
    {
        if (m_state->lives > 0)
        {
            m_model->Update(deltaTime);
        }
    }

    void Action()
    {
        if (m_state->lives > 0)
        {
            m_model->Action();
        }
    }

    void MoveRacketLeft(const double deltaTime)
    {
        if (m_state->lives > 0)
        {
            m_model->UpdateRacket(-RACKET_SPEED * deltaTime);
        }
    }

    void MoveRacketRight(const double deltaTime)
    {
        if (m_state->lives > 0)
        {
            m_model->UpdateRacket(RACKET_SPEED * deltaTime);
        }
    }

private:
    static constexpr double RACKET_SPEED = 15.0;
    ArcanoidModel::StatePtr m_state;
    std::shared_ptr<ArcanoidModel> m_model;

    void BindToModel()
    {
        m_model->Subscribe(this);
    }

    void Notify(const ArcanoidModel::StatePtr& state) override
    {
        m_state = state;
    }
};