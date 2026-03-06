//void motor_apply_pps(TIM_HandleTypeDef * htim, uint16_t channel, double pps_micro)
//{
//    if (pps_micro <= 0) {
//        HAL_TIM_PWM_Stop(htim, channel);
//        return;
//    }
//
//    uint32_t target_freq = (uint32_t)(pps_micro + 0.5);
//
//    if (target_freq == 0)
//    {
//        HAL_TIM_PWM_Stop(htim, channel);
//        return;
//    }
//
//    uint32_t timer_clock = HAL_RCC_GetPCLK2Freq();
//
//    if ((RCC->D2CFGR & RCC_D2CFGR_D2PPRE2) != RCC_D2CFGR_D2PPRE2_DIV1)
//    {
//        timer_clock *= 2;
//    }
//
//    uint32_t psc = 0;
//    uint32_t arr = 0;
//
//    if (target_freq < 4)
//    {
//        psc = 59999; // 240MHz / 60.000 = 4kHz
//    }
//    else if (target_freq < 40) {
//        psc = 5999;  // 40kHz
//    }
//    else {
//        psc = 239;   // 1MHz
//    }
//
//    // ARR = (f_timer / (PSC + 1) / freq_alvo) - 1
//    uint32_t f_base = timer_clock / (psc + 1);
//    arr = (uint32_t)((double)f_base / target_freq + 0.5) - 1;
//
//    // Overflow protection
//    if (arr > 65535) arr = 65535;
//    if (arr < 1) arr = 1;
//
//    // Apply to hardware
//    __HAL_TIM_SET_PRESCALER(htim, psc);
//    __HAL_TIM_SET_AUTORELOAD(htim, arr);
//    __HAL_TIM_SET_COMPARE(htim, channel, (arr + 1) / 2); // 50% Duty Cycle
//
//    htim->Instance->EGR = TIM_EGR_UG;
//
//    HAL_TIM_PWM_Start(htim, channel);
//}



void motor_apply_pps(TIM_HandleTypeDef * htim, uint16_t channel, double pps)
{
    if (pps <= 0.01) {
        HAL_TIM_PWM_Stop(htim, channel);
        return;
    }

    uint32_t timer_clock = HAL_RCC_GetPCLK2Freq() * 2;  // 240MHz
    uint32_t psc;
    uint32_t arr;

    // Calcula PSC e ARR baseado na frequência desejada
    if (pps < 4) {
        psc = 5999;  // Para ~0.17 pps (1ml/min), clock base = 40kHz
    } else if (pps < 40) {
        psc = 599;   // Clock base = 400kHz
    } else {
        psc = 239;   // Clock base = 1MHz
    }

    double f_base = (double)timer_clock / (psc + 1);
    arr = (uint32_t)((f_base / pps) + 0.5) - 1;

    if (arr > 65535) arr = 65535;
    if (arr < 1) arr = 1;

    // USA AS MACROS DO HAL para configurar
    __HAL_TIM_SET_PRESCALER(htim, psc);
    __HAL_TIM_SET_AUTORELOAD(htim, arr);

    // Força atualização dos registradores
    htim->Instance->EGR = TIM_EGR_UG;

    // Configura o duty cycle baseado no canal
    uint32_t compare = arr / 2;  // 50% duty cycle
    switch(channel) {
        case TIM_CHANNEL_2:
            __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_2, compare);
            break;
        case TIM_CHANNEL_3:
            __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_3, compare);
            break;
    }

    HAL_TIM_PWM_Start(htim, channel);
}

















//			bool update_ch2 = !(motor_params_equal(&ch2_params_, &last_ch2_params_));
//			if (update_ch2)
//			{
//				switch (ch2_params_.state)
//				{
//				// STOPPED
//				case CHANNEL_STATE__STOPPED:
//					HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_3);
//					break;
//
//				// GO BACKWARD
//				case CHANNEL_STATE__GO_BACKWARD:
//					set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);
//					constant_move(CHANNEL__CH2, CHANNEL_STATE__GO_BACKWARD);
//					break;
//
//				// GO FORWARD
//				case CHANNEL_STATE__GO_FORWARD:
//					set_microstep_drv8825(CHANNEL__CH2, MICROSTEP__1);
//					constant_move(CHANNEL__CH2, CHANNEL_STATE__GO_FORWARD);
//					break;
//
//				// INFUSING
//				case CHANNEL_STATE__INFUSING:
//
//					// Get K_fullmode
//					double K_ch2_;
//					if (syringe_diameter_ch2_ != last_syringe_diameter_ch2_)
//					{
//						K_ch2_ = get_K_fullmode(syringe_diameter_ch2_);
//						last_syringe_diameter_ch2_ = syringe_diameter_ch2_;
//					}
//
//					// Set direction
//					HAL_GPIO_WritePin(CH2_DIR_GPIO_Port, CH2_DIR_Pin, GPIO_PIN_RESET);
//
//					// Convert flow rate to ml/min
//					double flow_rate_ch2_ = get_flow_rate_ml_per_min(ch2_params_.flow_rate, ch2_params_.flow_unit);
//
//					// Apply microstepping
//					double pps_full = (flow_rate_ch2_/K_ch2_) / 60.0;    // [1/s]
//					int mstep = set_microstep(CHANNEL__CH2, pps_full);
//					double pps_micro = pps_full * mstep;
//					motor_apply_pps(&htim8, TIM_CHANNEL_3, pps_micro);
//					break;
//				}
//
//				// Update last params
//				last_ch2_params_ = ch2_params_;
//			}