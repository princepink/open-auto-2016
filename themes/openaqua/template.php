<?php

/**
 * Implements template_preprocess().
 */
function openaqua_preprocess(&$variables, $hook) {
	// set variables
	$variables['oaq_path'] = drupal_get_path('theme', 'aquamonte');
}

/**
 * Implements template_preprocess_block().
 */
function openaqua_preprocess_block(&$variables) {
	$oax = new OaXpress();
	$delta = $variables['block']->delta;
	$module = $variables['block']->module;
	if ($module == 'search' && $delta == 'form') {
		if (drupal_is_front_page()) {
			$dbl_args = array(
				'attrs' => array(
					'id' => 'keyvis',
					'class' => array(
						'expander',
					),
				),
			);
			$variables['oa_doubler'] = $oax->doubler($dbl_args, 'out');
			$variables['classes_array'][] = 'liner';
		} else {
			$dbl_args = array(
				'attrs' => array(
			#		'id' => 'keyvis',
					'class' => array(
						'liner',
					),
				),
			);
			$variables['oa_doubler'] = $oax->doubler($dbl_args, 'in');
		}
	}
}
?>