<?php

/**
 *	OaTax
 */
class OaTax extends OpenAuto {

	// Constances

	const PIN = 'oatax';		// programme identification name

	// Properties

	// Constructor

	public function __construct() {
		parent::__construct();
		$this->ini = $this->presets(self::PIN);
	}

	// Methods

	/**
	 *	fired by a function in .install file of this module.
	 */
	public function inst() {
		$vocs = $this->ini['vocabularies'];
		$labels = $this->ini['labels']['_vocabularies'];
		$i = -10;
		foreach ($vocs as $vmn) {
			if (!isset($labels[$vmn])) {
				continue;
			}
			$label = $labels[$vmn];
			$args = array(
				'name' => $label,
				'machine_name' => $vmn,
				'weight' => $i++,
			);
			$this->reg_voc($args);
			$this->reg_terms($vmn);
			$this->reg_aliases($vmn);
		}
	}

	/**
	 *	registers taxonomy vocabulary.
	 */
	public function reg_voc($basics) {
		$voc = (object) $basics;
		$_voc = taxonomy_vocabulary_machine_name_load($voc->machine_name);
		$voc->vid = $_voc ? $_voc->vid : null;		// if the vocabulary exsists, the data will be updated, else it will be created.
		$voc->module = 'oatax';
		taxonomy_vocabulary_save($voc);
	}

	/**
	 *	registers taxonomy terms.
	 */
	public function reg_terms($voc_machine_name) {
		// check voc alive
		$_voc = taxonomy_vocabulary_machine_name_load($voc_machine_name);
		if (!$_voc) {
			return;
		}

		$terms = isset($this->ini[$voc_machine_name]) ? $this->ini[$voc_machine_name] : array();
		$roots = isset($terms['_roots']) ? $terms['_roots'] : array();
		if (empty($roots)) {
			return;
		}

		$labels = $this->ini['labels']['_terms'];

		// lev.0 terms process
		$i = count($roots) * -1;
		foreach ($roots as $root_nice) {
			$label = isset($labels[$root_nice]) ? $labels[$root_nice] : $root_nice;
			$root = (object) array(
				'vid' => $_voc->vid,
				'name' => $label,
				'weight' => $i++,
				'parent' => 0,
			);
			taxonomy_term_save($root);
		}

		// lev.1 upper terms process
		foreach ($terms as $root_nice => $kids) {
			// escape sequences
			if (substr($root_nice, 0, 1) == '_') {
				continue;
			}
			$root_label = isset($labels[$root_nice]) ? $labels[$root_nice] : null;
			if (!$root_label) {
				continue;
			}
			$_roots = taxonomy_get_term_by_name($root_label, $voc_machine_name);
			$root = array_shift($_roots);
			if (empty($root)) {
				continue;
			}

			$i = count($kids) * -1;
			foreach ($kids as $nice) {
				$label = isset($labels[$nice]) ? $labels[$nice] : $nice;
				$term = (object) array(
					'vid' => $_voc->vid,
					'name' => $label,
					'weight' => $i++,
					'parent' => $root->tid,
				);
				taxonomy_term_save($term);
			}
		}
	}

	/**
	 *	registers taxonomy term aliases.
	 */
	public function reg_aliases($voc_machine_name) {
		$_voc = taxonomy_vocabulary_machine_name_load($voc_machine_name);
		$terms = isset($this->ini[$voc_machine_name]) ? $this->ini[$voc_machine_name] : array();
		if (!$_voc || empty($terms)) {
			return;
		}
		$labels = $this->ini['labels']['_terms'];
		foreach ($terms as $root_nice => $_terms) {
			foreach ($_terms as $nice) {
				$term_name = isset($labels[$nice]) ? $labels[$nice] : $nice;
				$_term = taxonomy_get_term_by_name($term_name, $voc_machine_name);
				$term = array_shift($_term);
				$paths = array(
					'source' => 'taxonomy/term/' . $term->tid,
					'alias' => $voc_machine_name . '/' . $nice,
				);
				path_save($paths);
			}
		}
	}

}

?>