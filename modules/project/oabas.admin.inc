<?php
/**
 *	@file	Form elements of the configurations for OA Base administration.
 */
function _oa_page_basics($form) {
	$form['oabas_disable_antis'] = array(
		'#type' => 'checkbox',
		'#title' => _('Disable antis'),
		'#default_value' => variable_get('oabas_disable_antis', FALSE),
		'#description' => t('Hasy shade of winter.'),
	);
/*
	$form['oabas_settings'] = array(
		'#type' => 'submit',
		'#value' => t('Submit'),
	);
*/
	$form = system_settings_form($form);
	$form['#submit'][] = '_disable_antis';
#	return system_settings_form($form);
	return $form;
}

function _oa_page_howto() {
	$form['oabas_fuga'] = array(
		'#type' => 'textfield',
		'#title' => t('Content'),
		'#default_value' => variable_get('oabas_fuga', FALSE),
		'#description' => t('Hasy shade of winter.'),
	);
	return $form;
}

function oabas_basics_form() {
	$oa = new OpenAuto();
	$settings = $oa->basis['settings'];
	$basics = $settings['basics'];
	$titles = $oa->basis['localizees']['settings'];
	$options = $oa->basis['localizees']['options'];
#	$descriptions = $oa->basis['descriptions']['_settings'];

	$form['oa_basics'] = array(
		'#type' => 'fieldset',
		'#title' => $oa->sany(t($titles['basics'])),
	#	'#weight' => 10,
	);

	foreach ($basics as $basic) {
		$form['oa_basics'][$basic] = array(
			'#type' => $basic == 'oa_description' ? 'textarea' : 'textfield',
			'#title' => isset($titles[$basic]) ? $oa->sany(t($titles[$basic])) : $basic,
			'#default_value' => variable_get($basic, ''),
		);
	}

	foreach ($settings as $group => $gr_settings) {
		if ($group == 'basics') {
			continue;
		}
		$form['oa_' . $group] = array(
			'#type' => 'fieldset',
			'#title' => $oa->sany(t($titles[$group])),
		#	'#description' => t('A sandbox for OpenAuto.'),
		);
		foreach ($gr_settings as $setting) {
			$presets = isset($oa->basis[$setting]) ? $oa->basis[$setting] : array();
			switch ($setting) {
				case 'oa_credit_type':
					if (empty($presets)) {
						$options = array();
						$default = null;
					} else {
			#			$pre_keys = array_keys($presets);
						$pre_keys = $presets['options'];
						$default = $pre_keys[0];
						foreach ($presets['options'] as $key) {
							$options[$key] = $oa->sany(t($options[$key]));
						}
/*
						foreach ($presets as $key => $vals) {
							$options[$key] = $oa->do_trans() ? $oa->g("settings:$key") : $vals['str'];
						}
*/
					}
					$form['oa_' . $group][$setting] = array(
						'#type' => 'radios',
						'#title' => $oa->sany(t($titles[$setting])),
						'#options' => $options,
						'#default_value' => variable_get($setting, $default),
					);
					break;
/*
				case 'oa_cc_code':
					$form['oa_' . $group][$setting] = array(
						'#type' => 'textarea',
						'#title' => $titles[$setting],
						'#default_value' => variable_get($setting),
					);
					break;
*/
				default:
					$form['oa_' . $group][$setting] = array(
						'#type' => 'textfield',
						'#title' => $oa->sany(t($titles[$setting])),
						'#default_value' => variable_get($setting),
					);
					break;
			}
		}
	}

	return system_settings_form($form);
}
