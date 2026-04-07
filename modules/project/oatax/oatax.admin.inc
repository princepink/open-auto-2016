<?php
/**
 *
 */
function _oatax_form($form, &$form_state, $args) {
#	global $items;
	$menu = menu_get_item('admin/openauto/oatax');
	$form['oa_tax_desc'] = array(
		'#type' => 'markup',
#		'#markup' => '<p>' . $menu['description'] . '</p>',
		'#markup' => "<p>$args</p>",
	);
	$form['oa_enable_taxes'] = array(
		'#type' => 'checkbox',
		'#title' => t('Enable taxonomies.'),
		'#default_value' => variable_get('oa_enable_taxes', FALSE),
	#	'#description' => t('Hasy shade of winter.'),
	);
	$form = system_settings_form($form);
	$form['#submit'][] = '_oa_enable_taxes';
	return $form;
}

/**
 * Enables OpenAuto Taxonomies.
 */
function _oa_enable_taxes(&$form, &$form_state) {
	$do = $form_state['values']['oa_enable_taxes'];
	$ini = _oa_get_ini(__DIR__);
	$taxes = $ini['taxonomies'];
	foreach ($taxes as $tax_key) {
		$voc = taxonomy_vocabulary_machine_name_load($tax_key);
		$tax = (object) array(
			'vid' => $voc ? $voc->vid : null,		// if the vocabulary exsists, the data will be updated, else it will be created.
			'name' => ucfirst($tax_key),
			'machine_name' => $tax_key,
			'module' => 'oatax',
		);
		if ($do) {
			taxonomy_vocabulary_save($tax);
		} elseif ($voc) {
			taxonomy_vocabulary_delete($voc->vid);
		}
	}
}
?>