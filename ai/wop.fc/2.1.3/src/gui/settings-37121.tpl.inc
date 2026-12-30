      }

      tdiv { id:t='offline_gai_section_fire'; width:t='pw'; flow:t='vertical'; display:t='hide'
      tdiv { width:t='pw'; height:t='1@buttonHeight'; flow:t='horizontal'
        activeText { text:t='本火控的调教方向为偏向玩家真实游玩的体验'; caption:t='yes'; width:t='0.74pw' }
        Button_text { width:t='0.25pw'; text:t='套用真人混编'; _on_click:t='onOfflineGaiHuman'; background-color:t='#35617B' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='普通车禁止对空' }
        ComboBox { id:t='offline_gai_fc_blockAir'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        textareaNoTab { width:t='0.54pw'; margin-left:t='0.025pw'; text:t='关闭后恢复原版近距离对空。防空车不受影响。' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='树木碰撞判定' }
        ComboBox { id:t='offline_gai_fc_trees'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        textareaNoTab { width:t='0.54pw'; margin-left:t='0.025pw'; text:t='检查树干等实体碰撞，树冠遮挡单独设置。' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='树冠遮挡敏感度' }
        ComboBox { id:t='offline_gai_fc_canopyOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_canopy'; width:t='pw'; height:t='ph'; min:t='50'; max:t='200'; step:t='5'; value:t='100'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_canopy_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='行进间远射误差' }
        ComboBox { id:t='offline_gai_fc_rollingOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_rolling'; width:t='pw'; height:t='ph'; min:t='25'; max:t='200'; step:t='5'; value:t='100'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_rolling_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='无激光测距误差' }
        ComboBox { id:t='offline_gai_fc_ranging'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_error'; width:t='pw'; height:t='ph'; min:t='10'; max:t='150'; step:t='5'; value:t='100'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_error_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='误差起始距离' }
        tdiv { width:t='0.15pw'; height:t='ph' }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_start'; width:t='pw'; height:t='ph'; min:t='300'; max:t='1500'; step:t='50'; value:t='650'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_start_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@dp'; margin-top:t='@blockInterval'; background-color:t='#35495A' }
      activeText { text:t='瞄准时间（反应倍率为 100% 时）'; caption:t='yes'; margin-top:t='@blockInterval' }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='连续对准时间' }
        ComboBox { id:t='offline_gai_fc_holdOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_hold'; width:t='pw'; height:t='ph'; min:t='50'; max:t='500'; step:t='25'; value:t='200'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_hold_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='接敌最低瞄准时间' }
        ComboBox { id:t='offline_gai_fc_firstOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_first'; width:t='pw'; height:t='ph'; min:t='0'; max:t='1200'; step:t='50'; value:t='350'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_first_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='远射 · 无激光' }
        ComboBox { id:t='offline_gai_fc_farOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_far'; width:t='pw'; height:t='ph'; min:t='0'; max:t='2500'; step:t='50'; value:t='900'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_far_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='远射 · 有激光' }
        ComboBox { id:t='offline_gai_fc_laserOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_laser'; width:t='pw'; height:t='ph'; min:t='0'; max:t='1500'; step:t='50'; value:t='250'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_laser_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='部分遮挡追加时间' }
        ComboBox { id:t='offline_gai_fc_coverOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_cover'; width:t='pw'; height:t='ph'; min:t='0'; max:t='1500'; step:t='50'; value:t='350'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_cover_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      textareaNoTab { id:t='offline_gai_fc_note'; width:t='pw'; text:t=''; margin-top:t='@blockInterval' }
      textareaNoTab { width:t='pw'; text:t='炮口偏离、遮挡或换目标会重计连续对准时间。行进间远射误差越大，碰巧无额外偏差的概率越低。'; margin-top:t='@blockInterval' }
      }

      tdiv { id:t='offline_gai_section_sight'; width:t='pw'; flow:t='vertical'; display:t='hide'
      activeText { caption:t='yes'; text:t='观察方向与扫视'; margin-top:t='@blockInterval' }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='拟真观察 · 视野' }
        ComboBox { id:t='offline_gai_fc_humanView'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_fov'; width:t='pw'; height:t='ph'; min:t='60'; max:t='130'; step:t='5'; value:t='100'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_fov_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='侧向扫视占比' }
        ComboBox { id:t='offline_gai_fc_sweepOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_sweep'; width:t='pw'; height:t='ph'; min:t='25'; max:t='150'; step:t='5'; value:t='100'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_sweep_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='远距离观察视角' }
        ComboBox { id:t='offline_gai_fc_scopeOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_scope'; width:t='pw'; height:t='ph'; min:t='10'; max:t='30'; step:t='2'; value:t='16'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_scope_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='听声与友军报点' }
        ComboBox { id:t='offline_gai_fc_cuesOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_bearing'; width:t='pw'; height:t='ph'; min:t='5'; max:t='35'; step:t='1'; value:t='14'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_bearing_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      textareaNoTab { width:t='pw'; text:t='行进时优先看路。听声和报点只提供大致方向，右侧角度是最大方向偏差。视角越窄，观察范围越小。'; margin-top:t='@blockInterval' }
      activeText { caption:t='yes'; text:t='目标辨认与炮声定位'; margin-top:t='2@blockInterval' }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='基础辨认时间' }
        tdiv { width:t='0.15pw'; height:t='ph' }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_identify'; width:t='pw'; height:t='ph'; min:t='30'; max:t='200'; step:t='5'; value:t='100'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_identify_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='未开火露头追加' }
        ComboBox { id:t='offline_gai_fc_ridgeOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_ridge'; width:t='pw'; height:t='ph'; min:t='0'; max:t='3000'; step:t='50'; value:t='800'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_ridge_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='露头加时起点' }
        tdiv { width:t='0.15pw'; height:t='ph' }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_ridgeAt'; width:t='pw'; height:t='ph'; min:t='300'; max:t='1600'; step:t='50'; value:t='650'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_ridgeAt_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      tdiv { width:t='pw'; height:t='1@buttonHeight'; margin-top:t='@blockInterval'; flow:t='horizontal'
        textareaNoTab { width:t='0.245pw'; text:t='开火后判断来向' }
        ComboBox { id:t='offline_gai_fc_bearingOn'; width:t='0.15pw'; on_select:t='onOfflineGaiFire'
          option { optiontext { text:t='关闭' } }
          option { optiontext { text:t='开启' } }
        }
        tdiv { width:t='0.40pw'; margin-left:t='0.025pw'; height:t='ph'
          slider { id:t='offline_gai_fc_locate'; width:t='pw'; height:t='ph'; min:t='0'; max:t='2000'; step:t='50'; value:t='550'
            on_change_value:t='onOfflineGaiFire'; focus_border{} tdiv{}
          }
        }
        activeText { id:t='offline_gai_fc_locate_text'; width:t='0.15pw'; margin-left:t='0.02pw'; text:t='' }
      }
      textareaNoTab { id:t='offline_gai_fc_hint'; width:t='pw'; text:t=''; margin-top:t='@blockInterval' }
      textareaNoTab { width:t='pw'; text:t='辨认后才转炮。追加时间随距离调整，已锁定的目标连续射击不会重置。关闭拟真观察可恢复旧索敌，据点情报修复始终保留。'; margin-top:t='@blockInterval' }
